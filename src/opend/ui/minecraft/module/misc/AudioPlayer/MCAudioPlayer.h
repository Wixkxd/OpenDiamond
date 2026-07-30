#pragma once

#include <string>
#include <memory>
#include <cmath>

// Include the refactored MIDI components
#include "MidiStructures.h"
#include "MidiParser.h"
#include "MidiPlayback.h"
#include "MidiFileManager.h"

// Original includes
#include <OpenDiamondConfig.h>
#include <utils/kernel.hpp>
#include <utils/VPadInput.h>
#include "../../../../interfaces/module/OpenDToggleModule.h"
#include "../../../MCHookEvent.h"

class OpenD;
namespace mc { class Minecraft; }

class MCAudioPlayer : public OpenDToggleModule, public MCHookEvent
{
public:
    explicit MCAudioPlayer(OpenD* opend);
    ~MCAudioPlayer() override = default;

    // Override methods
    void ModuleConfigMenu() override;
    void SyncConfig(toml::table& config) override;
    void Main() override;

private:
    // Note addresses
    static constexpr unsigned int note_bassattack = 0x109C65A0;
    static constexpr unsigned int note_bd = 0x109C659C;
    static constexpr unsigned int note_harp = 0x109C65A4;
    static constexpr unsigned int note_hat = 0x109C65A8;
    static constexpr unsigned int note_pling = 0x109C65AC;
    static constexpr unsigned int note_snare = 0x109C65B0;
    static constexpr unsigned int note_bell = 0x109C6A90;
    static constexpr unsigned int note_chime = 0x109C6A94;
    static constexpr unsigned int note_flute = 0x109C6A98;
    static constexpr unsigned int note_guitar = 0x109C6A9C;
    static constexpr unsigned int note_xylophone = 0x109C6A8C;

    // Core components
    std::unique_ptr<MidiPlayer::MidiFileManager> fileManager_;
    std::unique_ptr<MidiPlayer::MidiPlaybackEngine> playbackEngine_;
    MidiPlayer::MidiData currentMidiData_;

    // UI state
    int selectedFileIndex_ = 0;
    bool midiLoaded_ = false;
    bool scanStarted_ = false;
    bool first_time_ = true;

    // AudioPlayer settings
    bool hearYourself_ = true;
    bool playToOthers_ = false;
    bool playAtMyPosition_ = true;
    bool advancedMode_ = false;
    bool loop_ = false;
    float volume_ = 1.0f;

    // Internal methods
    void initializeComponents();
    void setupPlaybackCallbacks();

    void loadSelectedMidi();
    void playMinecraftNote(uint8_t channel, uint8_t note, uint8_t velocity);
    
    // UI helper methods
    void renderFileSelection();
    void renderPlaybackControls();
    void renderMidiInfo();
    
    // Minecraft-specific methods
    mc::Minecraft* getMinecraft() const;
    bool isMinecraftReady() const;
};