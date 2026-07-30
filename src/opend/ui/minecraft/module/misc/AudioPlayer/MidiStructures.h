#pragma once
#include <cstddef>
#include <vector>
#include <cstdint>

namespace MidiPlayer 
{
    // Represents a single MIDI event.
    struct MidiEvent
    {
        uint32_t deltaTime; // Time difference from the previous event in ticks.
        
        enum Type
        {
            NOTE_OFF,
            NOTE_ON,
            CONTROL_CHANGE,
            PROGRAM_CHANGE,
            PITCH_BEND,
            SET_TEMPO,
            END_OF_TRACK,
            UNKNOWN
        } type;

        uint8_t channel; // MIDI channel (0-15)

        // Data for the event, depending on its type.
        union EventData
        {
            struct
            {
                uint8_t note;     // Note number (0-127)
                uint8_t velocity; // Note velocity (0-127)
            } note;
            
            struct
            {
                uint8_t controller; // Controller number (0-127)
                uint8_t value;      // Controller value (0-127)
            } control;
            
            struct
            {
                uint8_t program; // Program (instrument) number (0-127)
            } programChange;
            
            struct
            {
                uint16_t value; // 14-bit pitch bend value (0-16383)
            } pitchBend;
            
            struct
            {
                uint32_t microsecondsPerQuarterNote; // Tempo in microseconds per quarter note
            } tempo;
        } data;
    };

    // Represents a single track in a MIDI file, containing a sequence of events.
    struct MidiTrack
    {
        std::vector<MidiEvent> events;
        
        void clear() { events.clear(); }
        bool empty() const { return events.empty(); }
        size_t size() const { return events.size(); }
    };

    // Represents the entire parsed MIDI file.
    struct MidiData
    {
        uint16_t format;     // MIDI format (0, 1, or 2)
        uint16_t trackCount; // Number of tracks
        uint16_t division;   // Ticks per quarter note or SMPTE time code
        std::vector<MidiTrack> tracks;

        void clear()
        {
            format = 0;
            trackCount = 0;
            division = 0;
            tracks.clear();
        }
        
        bool isValid() const
        {
            return format <= 2 && trackCount > 0 && division > 0;
        }
    };
}
