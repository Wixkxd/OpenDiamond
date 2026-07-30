#include "MidiPlayback.h"
#include <algorithm>
#include <cmath>

namespace MidiPlayer 
{
    MidiPlaybackEngine::MidiPlaybackEngine() = default;
    MidiPlaybackEngine::~MidiPlaybackEngine() = default;

    bool MidiPlaybackEngine::loadMidi(const MidiData& midiData)
    {
        stopPlayback();
        
        if (!midiData.isValid()) {
            midiLoaded_ = false;
            return false;
        }
        
        currentMidi_ = midiData;
        midiLoaded_ = true;
        resetTrackStates();
        
        return true;
    }

    void MidiPlaybackEngine::startPlayback()
    {
        if (!midiLoaded_) return;
        
        stopPlayback();
        initializePlayback();
        
        lastUpdateTimeNs_ = getCurrentTimeNs();
        isPlaying_ = true;
        isPaused_ = false;
    }

    void MidiPlaybackEngine::stopPlayback()
    {
        isPlaying_ = false;
        isPaused_ = false;
        resetTrackStates();
    }

    void MidiPlaybackEngine::pausePlayback()
    {
        if (isPlaying_) {
            isPaused_ = true;
        }
    }

    void MidiPlaybackEngine::resumePlayback()
    {
        if (isPaused_) {
            isPaused_ = false;
            lastUpdateTimeNs_ = getCurrentTimeNs();
        }
    }

    void MidiPlaybackEngine::setLoop(bool loop)
    {
        loop_ = loop;
    }

    void MidiPlaybackEngine::update()
    {
        if (!isPlaying_ || isPaused_ || !midiLoaded_) {
            return;
        }

        uint64_t currentTimeNs = getCurrentTimeNs();
        double deltaTimeSeconds = (currentTimeNs - lastUpdateTimeNs_) / 1000000000.0;
        lastUpdateTimeNs_ = currentTimeNs;

        updateTrackStates(deltaTimeSeconds);

        if (allTracksFinished()) {
            if (loop_) {
                startPlayback();
            } else {
                stopPlayback();
            }
        }
    }

    double MidiPlaybackEngine::getProgress() const
    {
        if (!midiLoaded_ || trackStates_.empty()) {
            return 0.0;
        }

        // Calculate progress based on the track with the most events processed
        double maxProgress = 0.0;
        for (size_t i = 0; i < trackStates_.size() && i < currentMidi_.tracks.size(); ++i) {
            if (!currentMidi_.tracks[i].empty()) {
                double trackProgress = static_cast<double>(trackStates_[i].nextEventIndex) / 
                                     currentMidi_.tracks[i].size();
                maxProgress = std::max(maxProgress, trackProgress);
            }
        }
        
        return std::min(maxProgress, 1.0);
    }

    void MidiPlaybackEngine::initializePlayback()
    {
        currentBPM_ = 120.0; // Default tempo

        // Look for initial tempo in first track (common in Format 1 MIDI)
        if (!currentMidi_.tracks.empty()) {
            for (const auto& event : currentMidi_.tracks[0].events) {
                if (event.deltaTime > 0 && event.type != MidiEvent::SET_TEMPO) {
                    break; // Past initial meta-events
                }
                if (event.type == MidiEvent::SET_TEMPO) {
                    currentBPM_ = 60000000.0 / event.data.tempo.microsecondsPerQuarterNote;
                    if (tempoChangeCallback_) {
                        tempoChangeCallback_(currentBPM_);
                    }
                    break;
                }
            }
        }

        trackStates_.resize(currentMidi_.trackCount);
        double ticksPerSecond = calculateTicksPerSecond();

        for (uint16_t i = 0; i < currentMidi_.trackCount; ++i) {
            trackStates_[i].reset();
            
            if (!currentMidi_.tracks[i].empty() && ticksPerSecond > 0) {
                trackStates_[i].secondsUntilNextEvent = 
                    currentMidi_.tracks[i].events[0].deltaTime / ticksPerSecond;
            }
        }
    }

    void MidiPlaybackEngine::updateTrackStates(double deltaTimeSeconds)
    {
        double ticksPerSecond = calculateTicksPerSecond();
        if (ticksPerSecond <= 0) {
            stopPlayback();
            return;
        }

        for (uint16_t i = 0; i < currentMidi_.trackCount; ++i) {
            if (i >= trackStates_.size() || 
                trackStates_[i].nextEventIndex >= currentMidi_.tracks[i].events.size()) {
                continue; // Track finished
            }

            trackStates_[i].secondsUntilNextEvent -= deltaTimeSeconds;

            while (trackStates_[i].secondsUntilNextEvent <= 0) {
                const auto& event = currentMidi_.tracks[i].events[trackStates_[i].nextEventIndex];
                processEvent(event, i);

                trackStates_[i].nextEventIndex++;

                if (trackStates_[i].nextEventIndex >= currentMidi_.tracks[i].events.size() ||
                    event.type == MidiEvent::END_OF_TRACK) {
                    break; // End of track
                }

                // Schedule next event
                const auto& nextEvent = currentMidi_.tracks[i].events[trackStates_[i].nextEventIndex];
                double timeForNextEvent = nextEvent.deltaTime / ticksPerSecond;
                trackStates_[i].secondsUntilNextEvent += timeForNextEvent;

                // Recalculate ticksPerSecond in case tempo changed
                ticksPerSecond = calculateTicksPerSecond();
                if (ticksPerSecond <= 0) return;
            }
        }
    }

    void MidiPlaybackEngine::processEvent(const MidiEvent& event, uint16_t trackIndex)
    {
        switch (event.type) {
        case MidiEvent::NOTE_ON:
            if (noteOnCallback_) {
                noteOnCallback_(event.channel, event.data.note.note, event.data.note.velocity);
            }
            break;
            
        case MidiEvent::NOTE_OFF:
            if (noteOffCallback_) {
                noteOffCallback_(event.channel, event.data.note.note, event.data.note.velocity);
            }
            break;
            
        case MidiEvent::SET_TEMPO:
            if (event.data.tempo.microsecondsPerQuarterNote > 0) {
                currentBPM_ = 60000000.0 / event.data.tempo.microsecondsPerQuarterNote;
                if (tempoChangeCallback_) {
                    tempoChangeCallback_(currentBPM_);
                }
            }
            break;
            
        default:
            // Other events can be handled here if needed
            break;
        }
    }

    double MidiPlaybackEngine::calculateTicksPerSecond() const
    {
        if (currentMidi_.division <= 0) return 0;
        return (currentMidi_.division * currentBPM_) / 60.0;
    }

    uint64_t MidiPlaybackEngine::getCurrentTimeNs() const
    {
        return std::chrono::duration_cast<std::chrono::nanoseconds>(
            std::chrono::steady_clock::now().time_since_epoch()).count();
    }

    bool MidiPlaybackEngine::allTracksFinished() const
    {
        for (size_t i = 0; i < trackStates_.size() && i < currentMidi_.tracks.size(); ++i) {
            if (trackStates_[i].nextEventIndex < currentMidi_.tracks[i].events.size()) {
                return false;
            }
        }
        return true;
    }

    void MidiPlaybackEngine::resetTrackStates()
    {
        trackStates_.clear();
    }
}