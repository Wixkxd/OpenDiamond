#include "MidiParser.h"

namespace MidiPlayer 
{
    bool MidiParser::parse(const std::string& filePath, MidiData& midiData)
    {
        midiData.clear();
        
        std::ifstream fileStream(filePath, std::ios::binary);
        if (!fileStream.is_open()) {
            return false;
        }

        // Read the entire file into memory for optimized parsing
        std::string fileContent((std::istreambuf_iterator<char>(fileStream)),
                               std::istreambuf_iterator<char>());
        fileStream.close();

        std::istringstream file(fileContent);

        // Parse header
        char chunkType[5] = {0};
        file.read(chunkType, 4);
        uint32_t headerLength = readBigEndian<uint32_t>(file);
        
        if (!validateHeader(std::string(chunkType), headerLength)) {
            return false;
        }

        // Read header data
        midiData.format = readBigEndian<uint16_t>(file);
        midiData.trackCount = readBigEndian<uint16_t>(file);
        midiData.division = readBigEndian<uint16_t>(file);

        // Skip any extra header bytes
        if (headerLength > 6) {
            file.seekg(headerLength - 6, std::ios_base::cur);
        }

        midiData.tracks.resize(midiData.trackCount);

        // Parse each track
        for (uint16_t i = 0; i < midiData.trackCount; ++i)
        {
            // Find track chunk
            while (!file.eof())
            {
                file.read(chunkType, 4);
                if (file.gcount() < 4) break;
                
                if (std::string(chunkType) == "MTrk") {
                    break;
                }
                
                // Skip unknown chunk
                uint32_t chunkLen = readBigEndian<uint32_t>(file);
                file.seekg(chunkLen, std::ios_base::cur);
            }
            
            if (std::string(chunkType) != "MTrk") continue;

            uint32_t trackLength = readBigEndian<uint32_t>(file);
            if (!parseTrack(file, midiData.tracks[i], trackLength)) {
                return false;
            }
        }
        
        return midiData.isValid();
    }

    bool MidiParser::parseTrack(std::istream& file, MidiTrack& track, uint32_t trackLength)
    {
        auto trackStartPos = file.tellg();
        auto trackEndPos = trackStartPos + static_cast<std::streamoff>(trackLength);
        uint8_t lastStatusByte = 0;

        while (file.tellg() < trackEndPos)
        {
            MidiEvent event{};
            if (!parseEvent(file, event, lastStatusByte, trackEndPos)) {
                break;
            }

            if (event.type != MidiEvent::UNKNOWN) {
                track.events.push_back(event);
            }

            if (event.type == MidiEvent::END_OF_TRACK) {
                break;
            }
        }

        file.seekg(trackEndPos);
        return true;
    }

    bool MidiParser::parseEvent(std::istream& file, MidiEvent& event, uint8_t& lastStatusByte, 
                               std::streamoff trackEndPos)
    {
        event.deltaTime = readVLQ(file);

        uint8_t statusByte = file.peek();
        if (statusByte < 0x80) {
            statusByte = lastStatusByte; // Running status
        } else {
            file.get(); // Consume status byte
            lastStatusByte = statusByte;
        }

        if (statusByte == 0) return false;

        uint8_t messageType = statusByte & 0xF0;
        event.channel = statusByte & 0x0F;

        switch (messageType)
        {
        case 0x80: // Note Off
            event.type = MidiEvent::NOTE_OFF;
            event.data.note.note = file.get();
            event.data.note.velocity = file.get();
            break;
            
        case 0x90: // Note On
            event.type = MidiEvent::NOTE_ON;
            event.data.note.note = file.get();
            event.data.note.velocity = file.get();
            if (event.data.note.velocity == 0) {
                event.type = MidiEvent::NOTE_OFF; // Velocity 0 is Note Off
            }
            break;
            
        case 0xB0: // Control Change
            event.type = MidiEvent::CONTROL_CHANGE;
            event.data.control.controller = file.get();
            event.data.control.value = file.get();
            break;
            
        case 0xC0: // Program Change
            event.type = MidiEvent::PROGRAM_CHANGE;
            event.data.programChange.program = file.get();
            break;
            
        case 0xE0: // Pitch Bend
            event.type = MidiEvent::PITCH_BEND;
            {
                uint8_t lsb = file.get();
                uint8_t msb = file.get();
                event.data.pitchBend.value = (msb << 7) | lsb;
            }
            break;
            
        case 0xF0: // System Messages
            return parseSystemMessage(file, event, statusByte);
            
        default: // Aftertouch messages
            return parseAftertouchMessage(file, event, statusByte);
        }
        
        return true;
    }

    bool MidiParser::parseSystemMessage(std::istream& file, MidiEvent& event, uint8_t statusByte)
    {
        if (statusByte == 0xFF) { // Meta Event
            uint8_t metaType = file.get();
            uint32_t metaLength = readVLQ(file);
            
            switch (metaType)
            {
            case 0x2F: // End of Track
                event.type = MidiEvent::END_OF_TRACK;
                file.seekg(metaLength, std::ios_base::cur);
                return true;
                
            case 0x51: // Set Tempo
                event.type = MidiEvent::SET_TEMPO;
                if (metaLength == 3) {
                    uint8_t b1 = file.get();
                    uint8_t b2 = file.get();
                    uint8_t b3 = file.get();
                    event.data.tempo.microsecondsPerQuarterNote = (b1 << 16) | (b2 << 8) | b3;
                } else {
                    file.seekg(metaLength, std::ios_base::cur);
                    event.type = MidiEvent::UNKNOWN;
                }
                break;
                
            default:
                event.type = MidiEvent::UNKNOWN;
                file.seekg(metaLength, std::ios_base::cur);
                break;
            }
        } else if (statusByte == 0xF0 || statusByte == 0xF7) { // SysEx
            uint32_t sysexLength = (statusByte == 0xF0) ? readVLQ(file) : 0;
            file.seekg(sysexLength, std::ios_base::cur);
            event.type = MidiEvent::UNKNOWN;
        } else {
            event.type = MidiEvent::UNKNOWN;
        }
        
        return true;
    }

    bool MidiParser::parseAftertouchMessage(std::istream& file, MidiEvent& event, uint8_t statusByte)
    {
        event.type = MidiEvent::UNKNOWN;
        
        if ((statusByte & 0xF0) == 0xA0) { // Polyphonic Aftertouch
            file.seekg(2, std::ios_base::cur);
        } else if ((statusByte & 0xF0) == 0xD0) { // Channel Aftertouch
            file.seekg(1, std::ios_base::cur);
        } else {
            return false; // Unhandled message
        }
        
        return true;
    }

    uint32_t MidiParser::readVLQ(std::istream& is)
    {
        uint32_t value = 0;
        uint8_t byte;
        do {
            if (is.eof()) return 0;
            byte = is.get();
            value = (value << 7) | (byte & 0x7F);
        } while (byte & 0x80 && !is.eof());
        return value;
    }

    bool MidiParser::validateHeader(const std::string& chunkType, uint32_t headerLength)
    {
        return chunkType == "MThd" && headerLength >= 6;
    }
}