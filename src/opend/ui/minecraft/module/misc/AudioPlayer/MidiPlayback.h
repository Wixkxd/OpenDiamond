#pragma once
#include "MidiStructures.h"
#include <chrono>
#include <functional>

namespace MidiPlayer 
{
    struct PlaybackState
    {
        size_t nextEventIndex = 0;
        double secondsUntilNextEvent = 0.0;
        
        void reset() 
        {
            nextEventIndex = 0;
            secondsUntilNextEvent = 0.0;
        }
    };

    class MidiPlaybackEngine
    {
    public:
        using NoteOnCallback = std::function<void(uint8_t channel, uint8_t note, uint8_t velocity)>;
        using NoteOffCallback = std::function<void(uint8_t channel, uint8_t note, uint8_t velocity)>;
        using TempoChangeCallback = std::function<void(double newBPM)>;

        MidiPlaybackEngine();
        ~MidiPlaybackEngine();

        // Setup callbacks for MIDI events
        void setNoteOnCallback(NoteOnCallback callback) { noteOnCallback_ = callback; }
        void setNoteOffCallback(NoteOffCallback callback) { noteOffCallback_ = callback; }
        void setTempoChangeCallback(TempoChangeCallback callback) { tempoChangeCallback_ = callback; }

        // Playback control
        bool loadMidi(const MidiData& midiData);
        void startPlayback();
        void stopPlayback();
        void pausePlayback();
        void resumePlayback();
        
        // Update function - call this regularly from your main loop
        void update();

        // Status queries
        void setLoop(bool loop);
        bool isPlaying() const { return isPlaying_; }
        bool isPaused() const { return isPaused_; }
        bool isLoaded() const { return midiLoaded_; }
        bool isLooping() const { return loop_; }
        double getCurrentBPM() const { return currentBPM_; }
        double getProgress() const; // Returns 0.0 to 1.0

    private:
        // Internal state
        bool midiLoaded_ = false;
        bool isPlaying_ = false;
        bool isPaused_ = false;
        bool loop_ = false;
        
        MidiData currentMidi_;
        std::vector<PlaybackState> trackStates_;
        
        double currentBPM_ = 120.0;
        uint64_t lastUpdateTimeNs_ = 0;
        
        // Callbacks
        NoteOnCallback noteOnCallback_;
        NoteOffCallback noteOffCallback_;
        TempoChangeCallback tempoChangeCallback_;
        
        // Internal methods
        void initializePlayback();
        void updateTrackStates(double deltaTimeSeconds);
        void processEvent(const MidiEvent& event, uint16_t trackIndex);
        double calculateTicksPerSecond() const;
        uint64_t getCurrentTimeNs() const;
        bool allTracksFinished() const;
        void resetTrackStates();
    };
}