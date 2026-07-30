#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "MCAudioPlayer.h"
#include <opend/ui/OpenD.h>
#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/world/level/Level.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/network/listener/ClientPacketListener.hpp>
#include <libs/mc/network/packet/clientbound/ClientboundSoundPacket.hpp>
#include <libs/mc/client/nn/NQRNetworkManager_WiiU.hpp>

MCAudioPlayer::MCAudioPlayer(OpenD* opend)
    : OpenDToggleModule(opend, ("AudioPlayer"), OPEN_D_MESSAGE_MISC_AUDIO_PLAYER, OPEN_D_TEXTURE_NULL)
{
    initializeComponents();
    setupPlaybackCallbacks();
}

void MCAudioPlayer::initializeComponents()
{
#ifdef __COMPILE_ELF__
    fileManager_ = std::make_unique<MidiPlayer::MidiFileManager>("sd:/OpenDiamond/audio");
#else
    fileManager_ = std::make_unique<MidiPlayer::MidiFileManager>("OpenDiamond/audio");
#endif
    playbackEngine_ = std::make_unique<MidiPlayer::MidiPlaybackEngine>();
}

void MCAudioPlayer::setupPlaybackCallbacks()
{
    // Setup note on callback
    playbackEngine_->setNoteOnCallback([this](uint8_t channel, uint8_t note, uint8_t velocity) {
        playMinecraftNote(channel, note, velocity);
    });

    // Setup tempo change callback (optional logging)
    playbackEngine_->setTempoChangeCallback([](double newBPM) {
        DEBUG_FUNCTION_LINE("Tempo changed to: %.2f BPM", newBPM);
    });
}


void MCAudioPlayer::loadSelectedMidi()
{
    DEBUG_FUNCTION_LINE();
    if (fileManager_->getFileCount() == 0 || selectedFileIndex_ < 0) {
        return;
    }

    std::string filePath = fileManager_->getFilePath(selectedFileIndex_);
    if (filePath.empty()) {
        return;
    }

    // Stop current playback
    if (playbackEngine_->isPlaying()) {
        playbackEngine_->stopPlayback();
    }

    // Parse and load MIDI
    if (MidiPlayer::MidiParser::parse(filePath, currentMidiData_)) {
        midiLoaded_ = playbackEngine_->loadMidi(currentMidiData_);
        
        if (midiLoaded_) {
            auto fileNames = fileManager_->getFileNames();
            const auto& fileName = fileNames[selectedFileIndex_];
            DEBUG_FUNCTION_LINE("MIDI loaded: %s, format %d, %d tracks, division %d", 
                              fileName.c_str(), currentMidiData_.format, 
                              currentMidiData_.trackCount, currentMidiData_.division);
        } else {
            DEBUG_FUNCTION_LINE("Failed to load MIDI into playback engine");
        }
    } else {
        DEBUG_FUNCTION_LINE("Failed to parse MIDI file: %s", filePath.c_str());
        midiLoaded_ = false;
    }
}

void MCAudioPlayer::ModuleConfigMenu()
{
    OpenDModule::ModuleConfigMenu();
    GHUI::TextUnformatted(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_AUDIO_PLAYER_WARNING]);

    const char* updateButtonText = fileManager_->isScanInProgress() ? opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_AUDIO_PLAYER_UPDATE] : opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_AUDIO_PLAYER_UPDATE];
    if (GHUI::Button(updateButtonText, fileManager_->isScanInProgress())) {
        fileManager_->startScan();
        scanStarted_ = true;
    }
    
    GHUI::Separator();

    if (fileManager_->getFileCount() == 0) {
        GHUI::Text(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_AUDIO_PLAYER_NO_FILES]);
        return;
    }

    renderFileSelection();
    renderPlaybackControls();
    
    if (midiLoaded_) {
        renderMidiInfo();
    }

    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_AUDIO_PLAYER_HEAR_YOURSELF], &hearYourself_);
    InsertConfig("hearYourself", hearYourself_);
    
    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_AUDIO_PLAYER_PLAY_TO_OTHERS], &playToOthers_);
    InsertConfig("playToOthers", playToOthers_);
    
    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_AUDIO_PLAYER_PLAY_AT_MY_POSITION], &playAtMyPosition_); 
    InsertConfig("playAtMyPosition", playAtMyPosition_);

    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_AUDIO_PLAYER_ADVANCED_MODE], &advancedMode_);
    InsertConfig("advancedMode", advancedMode_);
    GHUI::SliderFloat(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_AUDIO_PLAYER_VOLUME], &volume_, 0.0f, 2.0f);
    InsertConfig("volume", volume_);
    GHUI::Separator();

    if (GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_AUDIO_PLAYER_LOOP], &loop_)) {
        if (playbackEngine_) {
            playbackEngine_->setLoop(loop_);
        }
    }


}

void MCAudioPlayer::renderFileSelection()
{
    auto fileNames = fileManager_->getFileNames();
    if (fileNames.empty())
        return;
    if (selectedFileIndex_ < 0 || selectedFileIndex_ >= static_cast<int>(fileNames.size()))
        selectedFileIndex_ = 0;
    const std::string& currentFileName = fileNames[selectedFileIndex_];

    GHUI::SameLine();
    if (GHUI::BeginCombo(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_AUDIO_PLAYER_SELECT_MIDI], currentFileName.c_str())) {
        for (int i = 0; i < static_cast<int>(fileNames.size()); ++i) {
            bool isSelected = (selectedFileIndex_ == i);

            if (GHUI::Selectable(fileNames[i].c_str(), isSelected)) {
                if (selectedFileIndex_ != i) {
                    if (playbackEngine_->isPlaying()) {
                        playbackEngine_->stopPlayback();
                    }
                    midiLoaded_ = false;
                    selectedFileIndex_ = i;
                }
            }
            
            if (isSelected) {
                GHUI::SetItemDefaultFocus();
            }
        }
        GHUI::EndCombo();
    }

    if (GHUI::Button(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_AUDIO_PLAYER_LOAD_MIDI])) {
        loadSelectedMidi();
    }
}

void MCAudioPlayer::renderPlaybackControls()
{
    if (!midiLoaded_) return;

    GHUI::SameLine();
    GHUI::Text(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_AUDIO_PLAYER_MIDI_LOADED]);

    if (playbackEngine_->isPlaying()) {
        if (playbackEngine_->isPaused()) {
            if (GHUI::Button(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_AUDIO_PLAYER_RESUME])) {
                playbackEngine_->resumePlayback();
            }
        } else {
            if (GHUI::Button(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_AUDIO_PLAYER_PAUSE])) {
                playbackEngine_->pausePlayback();
            }
        }
        
        GHUI::SameLine();
        if (GHUI::Button(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_AUDIO_PLAYER_STOP])) {
            playbackEngine_->stopPlayback();
        }
    } else {
        if (GHUI::Button(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_AUDIO_PLAYER_PLAY])) {
            playbackEngine_->startPlayback();
        }
    }

    // Progress bar
    if (playbackEngine_->isPlaying() || playbackEngine_->isPaused()) {
        float progress = static_cast<float>(playbackEngine_->getProgress());
        GHUI::ProgressBar(progress, GHVec2(0, 0), opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_AUDIO_PLAYER_PROGRESS]);
        
        GHUI::Text((std::string(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_AUDIO_PLAYER_BPM]) + "%.1f").c_str(), playbackEngine_->getCurrentBPM());
    }
}

void MCAudioPlayer::renderMidiInfo()
{
    size_t totalEvents = 0;
    for (const auto& track : currentMidiData_.tracks) {
        totalEvents += track.size();
    }
    
    GHUI::Text(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_AUDIO_PLAYER_INFO], 
               currentMidiData_.format, currentMidiData_.trackCount, totalEvents);
}

void MCAudioPlayer::SyncConfig(toml::table& config)
{
    OpenDToggleModule::SyncConfig(config);

    hearYourself_ = GetConfig("hearYourself", true);
    playToOthers_ = GetConfig("playToOthers", false);
    playAtMyPosition_ = GetConfig("playAtMyPosition", true);
    advancedMode_ = GetConfig("advancedMode", false);
    loop_ = GetConfig("Loop", false);
    volume_ = GetConfig("volume", 1.0f);

    if (playbackEngine_) {
        playbackEngine_->setLoop(loop_);
    }
}

void MCAudioPlayer::Main()
{
#if OPEND_EDITION == OPEND_EDITION_FREE || OPEND_EDITION == OPEND_EDITION_PREMIUM
    nn::NQRNetworkManager_WiiU *networkManager = nn::NQRNetworkManager_WiiU::getInstance();
    if (!networkManager)
            return;
    if(!networkManager->IsHost())
        return;
#endif
    if (!IsEnable()) {
        if (playbackEngine_->isPlaying()) {
            playbackEngine_->stopPlayback();
        }
        return;
    }

    if (!isMinecraftReady()) {
        if (playbackEngine_->isPlaying()) {
            playbackEngine_->stopPlayback();
        }
        return;
    }

    // Update playback engine
    playbackEngine_->update();

    // Handle asynchronous file scanning
    if (first_time_) {
        fileManager_->startScan();
        scanStarted_ = true;
        first_time_ = false;
    }

    if (scanStarted_ && !fileManager_->isScanInProgress()) {
        // Scan just finished
        scanStarted_ = false;
        
        // Reset selection if it's out of bounds
        if (selectedFileIndex_ >= static_cast<int>(fileManager_->getFileCount())) {
            selectedFileIndex_ = 0;
        }
        
        // Reset loaded status when file list changes
        if (playbackEngine_->isPlaying()) {
            playbackEngine_->stopPlayback();
        }
        midiLoaded_ = false;
        
        DEBUG_FUNCTION_LINE("MCAudioPlayer: Found %zu MIDI files", fileManager_->getFileCount());
    }
}

void MCAudioPlayer::playMinecraftNote(uint8_t channel, uint8_t note, uint8_t velocity)
{
    if (!hearYourself_ && !playToOthers_) {
        return;
    }

    try {
        if (!isMinecraftReady()) return;
        
        auto player = getMinecraft()->thePlayer;
        if (!player) return;

        auto level = player->level;
        if (!level) return;

        mc::SoundEvent* sound = nullptr;
        float pitch = 1.0f;
        float volume = (velocity / 127.0f) * volume_;

        if (advancedMode_) {
            if (channel == 9) { // Percussion channel (MIDI channel 10)
                pitch = 1.0f; // Percussion sounds are generally not pitched in the same way.

                // A small subset of General MIDI drum map
                switch (note) {
                    case 35: // Acoustic Bass Drum
                    case 36: // Bass Drum 1
                        sound = *(mc::SoundEvent**)note_bd;
                        break;
                    case 38: // Acoustic Snare
                    case 40: // Electric Snare
                        sound = *(mc::SoundEvent**)note_snare;
                        break;
                    case 42: // Closed Hi-Hat
                    case 44: // Pedal Hi-Hat
                    case 46: // Open Hi-Hat
                        sound = *(mc::SoundEvent**)note_hat;
                        break;
                    default:
                        return;
                }
            } else { // Melodic channels
                pitch = std::pow(2.0f, (note - 66.0f) / 12.0f);

                const float minPitch = 0.25f;
                if (pitch < minPitch)
                    pitch *= 2.0f;

                static const unsigned int melodic_sounds[] = {
                    note_harp,
                    note_harp, // guitar
                    note_bell,
                    note_flute,
                    note_chime,
                    note_xylophone,
                    note_bassattack,
                    note_pling
                };
                const int num_melodic_sounds = sizeof(melodic_sounds) / sizeof(melodic_sounds[0]);

                int sound_index = 0;
                if (channel < 9) {
                    sound_index = channel % num_melodic_sounds;
                } else if (channel > 9) {
                    sound_index = (channel - 1) % num_melodic_sounds;
                }
                sound = *(mc::SoundEvent**)melodic_sounds[sound_index];
            }
        } else if (channel != 9) {
            sound = *(mc::SoundEvent**)note_harp;
            pitch = std::pow(2.0f, (note - 66.0f) / 12.0f);
        }

        if (!sound) {
            return;
        }

        double soundX = player->position.x;
        double soundY = player->position.y;
        double soundZ = player->position.z;

        // Play for other players via network packet
        if (playToOthers_ && player->packetListener) {
            if (playAtMyPosition_) {
                mc_boost::shared_ptr<mc::Packet> soundPacket(
                    mc::ClientboundSoundPacket::__ct(nullptr, sound, 
                                                   mc::SoundSource::RECORDS,
                                                   soundX, soundY, soundZ,
                                                   volume, pitch));
                if (soundPacket) {
                    player->packetListener->send(soundPacket);
                    soundPacket->deletePacket();
                }
            } else { // Corresponds to !playAtMyPosition_
                for (auto& sendPlayer : level->players) {
                    if (!sendPlayer) continue;

                    mc_boost::shared_ptr<mc::Packet> soundPacket(
                        mc::ClientboundSoundPacket::__ct(nullptr, sound, 
                                                       mc::SoundSource::RECORDS,
                                                       sendPlayer->position.x, 
                                                       sendPlayer->position.y, 
                                                       sendPlayer->position.z,
                                                       volume, pitch));
                    if (soundPacket) {
                        player->packetListener->send(soundPacket);
                        soundPacket->deletePacket();
                    }
                }
            }
        }

        // Play for the local player
        if (hearYourself_) {
            level->playSound(player.get(), 
                            {static_cast<int>(soundX), 
                             static_cast<int>(soundY), 
                             static_cast<int>(soundZ)},
                            sound, mc::SoundSource::RECORDS,
                            volume, pitch, 1.0f);
        }
    }
    catch (const std::exception& e) {
        DEBUG_FUNCTION_LINE("Exception in playMinecraftNote: %s", e.what());
    }
    catch (...) {
        DEBUG_FUNCTION_LINE("Unknown exception in playMinecraftNote");
    }
}

mc::Minecraft* MCAudioPlayer::getMinecraft() const
{
    return mc::Minecraft::GetInstance();
}

bool MCAudioPlayer::isMinecraftReady() const
{
    auto minecraft = getMinecraft();
    return minecraft && minecraft->thePlayer && minecraft->thePlayer->level;
}

#endif // MICRO_DIAMOND_ENABLED
