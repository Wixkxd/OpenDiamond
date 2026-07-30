#pragma once
#include "MidiStructures.h"
#include <string>
#include <istream>
#include <fstream>
#include <sstream>

namespace MidiPlayer 
{
    // A simple, dependency-free MIDI file parser.
    class MidiParser
    {
    public:
        // Parses a MIDI file from the given path and populates a MidiData structure.
        static bool parse(const std::string& filePath, MidiData& midiData);
        
    private:
        // Reads a multi-byte value in big-endian format from a stream.
        template <typename T>
        static T readBigEndian(std::istream& is);
        
        // Reads a variable-length quantity (VLQ) from a stream.
        static uint32_t readVLQ(std::istream& is);
        
        // Parses a single track from the stream
        static bool parseTrack(std::istream& file, MidiTrack& track, uint32_t trackLength);
        
        // Parses a single MIDI event
        static bool parseEvent(std::istream& file, MidiEvent& event, uint8_t& lastStatusByte, 
                              std::streamoff trackEndPos);
        
        static bool parseSystemMessage(std::istream& file, MidiEvent& event, uint8_t statusByte);

        static bool parseAftertouchMessage(std::istream& file, MidiEvent& event, uint8_t statusByte);
        
        // Validates MIDI header
        static bool validateHeader(const std::string& chunkType, uint32_t headerLength);
    };

    // Template implementation
    template <typename T>
    T MidiParser::readBigEndian(std::istream& is)
    {
        T value = 0;
        for (size_t i = 0; i < sizeof(T); ++i)
        {
            if (is.eof()) return 0;
            value = (value << 8) | static_cast<uint8_t>(is.get());
        }
        return value;
    }
}