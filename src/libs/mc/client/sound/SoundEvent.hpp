#pragma once

#include <vector>
#include <cmath>

#include <utils/InstanceAddress.h>
#include <utils/strUtils.h>
#include "../../internal/std/string.hpp"

namespace mc_link {
	static const unsigned int random_successful_hit_10SoundEvent                = IA(0x109C61AC);
	static const unsigned int random_bow_10SoundEvent                           = IA(0x109C61B0);
	static const unsigned int mob_bat_idle_10SoundEvent                         = IA(0x109C61B4);
	static const unsigned int mob_bat_death_10SoundEvent                        = IA(0x109C61B8);
	static const unsigned int mob_bat_hurt_10SoundEvent                         = IA(0x109C61BC);
	static const unsigned int mob_bat_takeoff_10SoundEvent                      = IA(0x109C61C0);
	static const unsigned int mob_blaze_breath_10SoundEvent                     = IA(0x109C61C4);
	static const unsigned int fire_fire_10SoundEvent                            = IA(0x109C61C8);
	static const unsigned int mob_blaze_death_10SoundEvent                      = IA(0x109C61CC);
	static const unsigned int mob_blaze_hit_10SoundEvent                        = IA(0x109C61D0);
	static const unsigned int mob_ghast_fireball_10SoundEvent                   = IA(0x109C61D4);
	static const unsigned int entity_bobber_throw_10SoundEvent                  = IA(0x109C61D8);
	static const unsigned int entity_bobber_retrieve_10SoundEvent               = IA(0x109C61DC);
	static const unsigned int item_bottle_empty_10SoundEvent                    = IA(0x109C61E0);
	static const unsigned int item_bottle_fill_10SoundEvent                     = IA(0x109C61E4);
	static const unsigned int item_bottle_fill_dragonbreath_10SoundEvent        = IA(0x109C61E8);
	static const unsigned int block_brewing_stand_brew_10SoundEvent             = IA(0x109C61EC);
	static const unsigned int item_bucket_empty_10SoundEvent                    = IA(0x109C61F0);
	static const unsigned int item_bucket_empty_lava_10SoundEvent               = IA(0x109C61F4);
	static const unsigned int item_bucket_fill_10SoundEvent                     = IA(0x109C61F8);
	static const unsigned int item_bucket_fill_lava_10SoundEvent                = IA(0x109C61FC);
	static const unsigned int item_bucket_fill_fish_10SoundEvent                = IA(0x109C6200);
	static const unsigned int item_bucket_empty_fish_10SoundEvent               = IA(0x109C6204);
	static const unsigned int mob_cat_meow_10SoundEvent                         = IA(0x109C6208);
	static const unsigned int mob_cat_hit_10SoundEvent                          = IA(0x109C620C);
	static const unsigned int mob_cat_hiss_10SoundEvent                         = IA(0x109C6210);
	static const unsigned int mob_cat_hit_duplicate_10SoundEvent                = IA(0x109C6214);
	static const unsigned int mob_cat_purr_10SoundEvent                         = IA(0x109C6218);
	static const unsigned int mob_cat_purreow_10SoundEvent                      = IA(0x109C621C);
	static const unsigned int block_chest_close_10SoundEvent                    = IA(0x109C6220);
	static const unsigned int random_door_close_10SoundEvent                    = IA(0x109C6224);
	static const unsigned int block_chest_open_10SoundEvent                     = IA(0x109C6228);
	static const unsigned int mob_chicken_idle_10SoundEvent                     = IA(0x109C622C);
	static const unsigned int mob_chicken_hurt_10SoundEvent                     = IA(0x109C6230);
	static const unsigned int mob_chicken_plop_10SoundEvent                     = IA(0x109C6234);
	static const unsigned int mob_chicken_hurt_duplicate_10SoundEvent           = IA(0x109C6238);
	static const unsigned int mob_chicken_step_10SoundEvent                     = IA(0x109C623C);
	static const unsigned int block_chorus_flower_death_10SoundEvent            = IA(0x109C6240);
	static const unsigned int block_chorus_flower_grow_10SoundEvent             = IA(0x109C6244);
	static const unsigned int mob_endermen_portal_10SoundEvent                  = IA(0x109C6248);
	static const unsigned int dig_cloth_10SoundEvent                            = IA(0x109C624C);
	static const unsigned int step_cloth_10SoundEvent                           = IA(0x109C6250);
	static const unsigned int step_cloth_duplicate1_10SoundEvent                = IA(0x109C6254);
	static const unsigned int dig_cloth_duplicate_10SoundEvent                  = IA(0x109C6258);
	static const unsigned int step_cloth_duplicate2_10SoundEvent                = IA(0x109C625C);
	static const unsigned int random_click_10SoundEvent                         = IA(0x109C6260);
	static const unsigned int mob_cow_idle_10SoundEvent                         = IA(0x109C6264);
	static const unsigned int mob_cow_hurt_10SoundEvent                         = IA(0x109C6268);
	static const unsigned int mob_cow_hurt_duplicate_10SoundEvent               = IA(0x109C626C);
	static const unsigned int entity_cow_milk_10SoundEvent                      = IA(0x109C6270);
	static const unsigned int mob_cow_step_10SoundEvent                         = IA(0x109C6274);
	static const unsigned int mob_creeper_death_10SoundEvent                    = IA(0x109C6278);
	static const unsigned int mob_creeper_hurt_10SoundEvent                     = IA(0x109C627C);
	static const unsigned int random_fuse_10SoundEvent                          = IA(0x109C6280);
	static const unsigned int random_click_duplicate1_10SoundEvent              = IA(0x109C6284);
	static const unsigned int random_click_duplicate2_10SoundEvent              = IA(0x109C6288);
	static const unsigned int random_bow_duplicate1_10SoundEvent                = IA(0x109C628C);
	static const unsigned int mob_horse_donkey_idle_10SoundEvent                = IA(0x109C6290);
	static const unsigned int mob_horse_donkey_angry_10SoundEvent               = IA(0x109C6294);
	static const unsigned int mob_chicken_plop_duplicate_10SoundEvent           = IA(0x109C6298);
	static const unsigned int mob_horse_donkey_death_10SoundEvent               = IA(0x109C629C);
	static const unsigned int mob_horse_donkey_hit_10SoundEvent                 = IA(0x109C62A0);
	static const unsigned int random_bow_duplicate2_10SoundEvent                = IA(0x109C62A4);
	static const unsigned int mob_guardian_elder_idle_10SoundEvent              = IA(0x109C62A8);
	static const unsigned int mob_guardian_land_idle_10SoundEvent               = IA(0x109C62AC);
	static const unsigned int mob_guardian_curse_10SoundEvent                   = IA(0x109C62B0);
	static const unsigned int mob_guardian_elder_death_10SoundEvent             = IA(0x109C62B4);
	static const unsigned int mob_guardian_land_death_10SoundEvent              = IA(0x109C62B8);
	static const unsigned int mob_guardian_flop_10SoundEvent                    = IA(0x109C62BC);
	static const unsigned int mob_guardian_elder_hit_10SoundEvent               = IA(0x109C62C0);
	static const unsigned int mob_guardian_land_hit_10SoundEvent                = IA(0x109C62C4);
	static const unsigned int item_elytra_flying_10SoundEvent                   = IA(0x109C62C8);
	static const unsigned int block_enchantment_table_enchant_10SoundEvent      = IA(0x109C62CC);
	static const unsigned int block_enderchest_close_10SoundEvent               = IA(0x109C62D0);
	static const unsigned int block_enderchest_open_10SoundEvent                = IA(0x109C62D4);
	static const unsigned int mob_enderdragon_growl_10SoundEvent                = IA(0x109C62D8);
	static const unsigned int mob_enderdragon_end_10SoundEvent                  = IA(0x109C62DC);
	static const unsigned int random_explode_10SoundEvent                       = IA(0x109C62E0);
	static const unsigned int mob_enderdragon_wings_10SoundEvent                = IA(0x109C62E4);
	static const unsigned int mob_enderdragon_growl_duplicate_10SoundEvent      = IA(0x109C62E8);
	static const unsigned int random_fizz_10SoundEvent                          = IA(0x109C650C);
	static const unsigned int ambient_weather_thunder_10SoundEvent              = IA(0x109C6524);
	static const unsigned int note_bd_10SoundEvent                              = IA(0x109C659C);
	static const unsigned int note_bassattack_10SoundEvent                      = IA(0x109C65A0);
	static const unsigned int note_harp_10SoundEvent                            = IA(0x109C65A4);
	static const unsigned int note_hat_10SoundEvent                             = IA(0x109C65A8);
	static const unsigned int note_pling_10SoundEvent                           = IA(0x109C65AC);
	static const unsigned int random_click_duplicate3_10SoundEvent              = IA(0x109C6570);
	static const unsigned int note_snare_10SoundEvent                           = IA(0x109C65B0);
	static const unsigned int random_breath_10SoundEvent                        = IA(0x109C6678);
	static const unsigned int random_break_10SoundEvent                         = IA(0x109C673C);
	static const unsigned int mob_wolf_howl_10SoundEvent                        = IA(0x109C6928);
	static const unsigned int MG01_celebration_10SoundEvent                     = IA(0x109C69CC);
	static const unsigned int MG01_death_10SoundEvent                           = IA(0x109C69D4);
	static const unsigned int MG01_gracezero_10SoundEvent                       = IA(0x109C69DC);
	static const unsigned int MG01_lobby_10SoundEvent                           = IA(0x109C69E0);
	static const unsigned int MG01_lobbyaccent_10SoundEvent                     = IA(0x109C69E4);
	static const unsigned int MG01_lobbyzero_10SoundEvent                       = IA(0x109C69E8);
	static const unsigned int MG01_gamestart_10SoundEvent                       = IA(0x109C69EC);
	static const unsigned int MG02_gamestart_10SoundEvent                       = IA(0x109C69F8);
	static const unsigned int MG03_emeraldPointTick_10SoundEvent                = IA(0x109C6A64);
	static const unsigned int block_note_xylophone_10SoundEvent                 = IA(0x109C6A8C);
	static const unsigned int block_note_bell_10SoundEvent                      = IA(0x109C6A90);
	static const unsigned int block_note_chime_10SoundEvent                     = IA(0x109C6A94);
	static const unsigned int block_note_flute_10SoundEvent                     = IA(0x109C6A98);
	static const unsigned int block_note_guitar_10SoundEvent                    = IA(0x109C6A9C);
	static const unsigned int item_trident_riptide2_10SoundEvent                = IA(0x109C6B54);
}

namespace mc {
class alignas(4) SoundEvent {
	public:
	
	mstd::wstring name;
	unsigned int field_0x20;
	unsigned int field_0x24;
	unsigned int field_0x28;

	static std::vector<SoundEvent*> *soundEvents;
	
	static SoundEvent** getRandom_successful_hit() { return (SoundEvent**)mc_link::random_successful_hit_10SoundEvent; }
	static SoundEvent** getRandom_bow() { return (SoundEvent**)mc_link::random_bow_10SoundEvent; }
	static SoundEvent** getMob_bat_idle() { return (SoundEvent**)mc_link::mob_bat_idle_10SoundEvent; }
	static SoundEvent** getMob_bat_death() { return (SoundEvent**)mc_link::mob_bat_death_10SoundEvent; }
	static SoundEvent** getMob_bat_hurt() { return (SoundEvent**)mc_link::mob_bat_hurt_10SoundEvent; }
	static SoundEvent** getMob_bat_takeoff() { return (SoundEvent**)mc_link::mob_bat_takeoff_10SoundEvent; }
	static SoundEvent** getMob_blaze_breath() { return (SoundEvent**)mc_link::mob_blaze_breath_10SoundEvent; }
	static SoundEvent** getFire_fire() { return (SoundEvent**)mc_link::fire_fire_10SoundEvent; }
	static SoundEvent** getMob_blaze_death() { return (SoundEvent**)mc_link::mob_blaze_death_10SoundEvent; }
	static SoundEvent** getMob_blaze_hit() { return (SoundEvent**)mc_link::mob_blaze_hit_10SoundEvent; }
	static SoundEvent** getMob_ghast_fireball() { return (SoundEvent**)mc_link::mob_ghast_fireball_10SoundEvent; }
	static SoundEvent** getEntity_bobber_throw() { return (SoundEvent**)mc_link::entity_bobber_throw_10SoundEvent; }
	static SoundEvent** getEntity_bobber_retrieve() { return (SoundEvent**)mc_link::entity_bobber_retrieve_10SoundEvent; }
	static SoundEvent** getItem_bottle_empty() { return (SoundEvent**)mc_link::item_bottle_empty_10SoundEvent; }
	static SoundEvent** getItem_bottle_fill() { return (SoundEvent**)mc_link::item_bottle_fill_10SoundEvent; }
	static SoundEvent** getItem_bottle_fill_dragonbreath() { return (SoundEvent**)mc_link::item_bottle_fill_dragonbreath_10SoundEvent; }
	static SoundEvent** getBlock_brewing_stand_brew() { return (SoundEvent**)mc_link::block_brewing_stand_brew_10SoundEvent; }
	static SoundEvent** getItem_bucket_empty() { return (SoundEvent**)mc_link::item_bucket_empty_10SoundEvent; }
	static SoundEvent** getItem_bucket_empty_lava() { return (SoundEvent**)mc_link::item_bucket_empty_lava_10SoundEvent; }
	static SoundEvent** getItem_bucket_fill() { return (SoundEvent**)mc_link::item_bucket_fill_10SoundEvent; }
	static SoundEvent** getItem_bucket_fill_lava() { return (SoundEvent**)mc_link::item_bucket_fill_lava_10SoundEvent; }
	static SoundEvent** getItem_bucket_fill_fish() { return (SoundEvent**)mc_link::item_bucket_fill_fish_10SoundEvent; }
	static SoundEvent** getItem_bucket_empty_fish() { return (SoundEvent**)mc_link::item_bucket_empty_fish_10SoundEvent; }
	static SoundEvent** getMob_cat_meow() { return (SoundEvent**)mc_link::mob_cat_meow_10SoundEvent; }
	static SoundEvent** getMob_cat_hit() { return (SoundEvent**)mc_link::mob_cat_hit_10SoundEvent; }
	static SoundEvent** getMob_cat_hiss() { return (SoundEvent**)mc_link::mob_cat_hiss_10SoundEvent; }
	static SoundEvent** getMob_cat_hit_duplicate() { return (SoundEvent**)mc_link::mob_cat_hit_duplicate_10SoundEvent; }
	static SoundEvent** getMob_cat_purr() { return (SoundEvent**)mc_link::mob_cat_purr_10SoundEvent; }
	static SoundEvent** getMob_cat_purreow() { return (SoundEvent**)mc_link::mob_cat_purreow_10SoundEvent; }
	static SoundEvent** getBlock_chest_close() { return (SoundEvent**)mc_link::block_chest_close_10SoundEvent; }
	static SoundEvent** getRandom_door_close() { return (SoundEvent**)mc_link::random_door_close_10SoundEvent; }
	static SoundEvent** getBlock_chest_open() { return (SoundEvent**)mc_link::block_chest_open_10SoundEvent; }
	static SoundEvent** getMob_chicken_idle() { return (SoundEvent**)mc_link::mob_chicken_idle_10SoundEvent; }
	static SoundEvent** getMob_chicken_hurt() { return (SoundEvent**)mc_link::mob_chicken_hurt_10SoundEvent; }
	static SoundEvent** getMob_chicken_plop() { return (SoundEvent**)mc_link::mob_chicken_plop_10SoundEvent; }
	static SoundEvent** getMob_chicken_hurt_duplicate() { return (SoundEvent**)mc_link::mob_chicken_hurt_duplicate_10SoundEvent; }
	static SoundEvent** getMob_chicken_step() { return (SoundEvent**)mc_link::mob_chicken_step_10SoundEvent; }
	static SoundEvent** getBlock_chorus_flower_death() { return (SoundEvent**)mc_link::block_chorus_flower_death_10SoundEvent; }
	static SoundEvent** getBlock_chorus_flower_grow() { return (SoundEvent**)mc_link::block_chorus_flower_grow_10SoundEvent; }
	static SoundEvent** getMob_endermen_portal() { return (SoundEvent**)mc_link::mob_endermen_portal_10SoundEvent; }
	static SoundEvent** getDig_cloth() { return (SoundEvent**)mc_link::dig_cloth_10SoundEvent; }
	static SoundEvent** getStep_cloth() { return (SoundEvent**)mc_link::step_cloth_10SoundEvent; }
	static SoundEvent** getStep_cloth_duplicate1() { return (SoundEvent**)mc_link::step_cloth_duplicate1_10SoundEvent; }
	static SoundEvent** getDig_cloth_duplicate() { return (SoundEvent**)mc_link::dig_cloth_duplicate_10SoundEvent; }
	static SoundEvent** getStep_cloth_duplicate2() { return (SoundEvent**)mc_link::step_cloth_duplicate2_10SoundEvent; }
	static SoundEvent** getRandom_click() { return (SoundEvent**)mc_link::random_click_10SoundEvent; }
	static SoundEvent** getMob_cow_idle() { return (SoundEvent**)mc_link::mob_cow_idle_10SoundEvent; }
	static SoundEvent** getMob_cow_hurt() { return (SoundEvent**)mc_link::mob_cow_hurt_10SoundEvent; }
	static SoundEvent** getMob_cow_hurt_duplicate() { return (SoundEvent**)mc_link::mob_cow_hurt_duplicate_10SoundEvent; }
	static SoundEvent** getEntity_cow_milk() { return (SoundEvent**)mc_link::entity_cow_milk_10SoundEvent; }
	static SoundEvent** getMob_cow_step() { return (SoundEvent**)mc_link::mob_cow_step_10SoundEvent; }
	static SoundEvent** getMob_creeper_death() { return (SoundEvent**)mc_link::mob_creeper_death_10SoundEvent; }
	static SoundEvent** getMob_creeper_hurt() { return (SoundEvent**)mc_link::mob_creeper_hurt_10SoundEvent; }
	static SoundEvent** getRandom_fuse() { return (SoundEvent**)mc_link::random_fuse_10SoundEvent; }
	static SoundEvent** getRandom_click_duplicate1() { return (SoundEvent**)mc_link::random_click_duplicate1_10SoundEvent; }
	static SoundEvent** getRandom_click_duplicate2() { return (SoundEvent**)mc_link::random_click_duplicate2_10SoundEvent; }
	static SoundEvent** getRandom_bow_duplicate1() { return (SoundEvent**)mc_link::random_bow_duplicate1_10SoundEvent; }
	static SoundEvent** getMob_horse_donkey_idle() { return (SoundEvent**)mc_link::mob_horse_donkey_idle_10SoundEvent; }
	static SoundEvent** getMob_horse_donkey_angry() { return (SoundEvent**)mc_link::mob_horse_donkey_angry_10SoundEvent; }
	static SoundEvent** getMob_chicken_plop_duplicate() { return (SoundEvent**)mc_link::mob_chicken_plop_duplicate_10SoundEvent; }
	static SoundEvent** getMob_horse_donkey_death() { return (SoundEvent**)mc_link::mob_horse_donkey_death_10SoundEvent; }
	static SoundEvent** getMob_horse_donkey_hit() { return (SoundEvent**)mc_link::mob_horse_donkey_hit_10SoundEvent; }
	static SoundEvent** getRandom_bow_duplicate2() { return (SoundEvent**)mc_link::random_bow_duplicate2_10SoundEvent; }
	static SoundEvent** getMob_guardian_elder_idle() { return (SoundEvent**)mc_link::mob_guardian_elder_idle_10SoundEvent; }
	static SoundEvent** getMob_guardian_land_idle() { return (SoundEvent**)mc_link::mob_guardian_land_idle_10SoundEvent; }
	static SoundEvent** getMob_guardian_curse() { return (SoundEvent**)mc_link::mob_guardian_curse_10SoundEvent; }
	static SoundEvent** getMob_guardian_elder_death() { return (SoundEvent**)mc_link::mob_guardian_elder_death_10SoundEvent; }
	static SoundEvent** getMob_guardian_land_death() { return (SoundEvent**)mc_link::mob_guardian_land_death_10SoundEvent; }
	static SoundEvent** getMob_guardian_flop() { return (SoundEvent**)mc_link::mob_guardian_flop_10SoundEvent; }
	static SoundEvent** getMob_guardian_elder_hit() { return (SoundEvent**)mc_link::mob_guardian_elder_hit_10SoundEvent; }
	static SoundEvent** getMob_guardian_land_hit() { return (SoundEvent**)mc_link::mob_guardian_land_hit_10SoundEvent; }
	static SoundEvent** getItem_elytra_flying() { return (SoundEvent**)mc_link::item_elytra_flying_10SoundEvent; }
	static SoundEvent** getBlock_enchantment_table_enchant() { return (SoundEvent**)mc_link::block_enchantment_table_enchant_10SoundEvent; }
	static SoundEvent** getBlock_enderchest_close() { return (SoundEvent**)mc_link::block_enderchest_close_10SoundEvent; }
	static SoundEvent** getBlock_enderchest_open() { return (SoundEvent**)mc_link::block_enderchest_open_10SoundEvent; }
	static SoundEvent** getMob_enderdragon_growl() { return (SoundEvent**)mc_link::mob_enderdragon_growl_10SoundEvent; }
	static SoundEvent** getMob_enderdragon_end() { return (SoundEvent**)mc_link::mob_enderdragon_end_10SoundEvent; }
	static SoundEvent** getRandom_explode() { return (SoundEvent**)mc_link::random_explode_10SoundEvent; }
	static SoundEvent** getMob_enderdragon_wings() { return (SoundEvent**)mc_link::mob_enderdragon_wings_10SoundEvent; }
	static SoundEvent** getMob_enderdragon_growl_duplicate() { return (SoundEvent**)mc_link::mob_enderdragon_growl_duplicate_10SoundEvent; }
	static SoundEvent** getRandom_fizz() { return (SoundEvent**)mc_link::random_fizz_10SoundEvent; }
	static SoundEvent** getAmbient_weather_thunder() { return (SoundEvent**)mc_link::ambient_weather_thunder_10SoundEvent; }
	static SoundEvent** getNote_bd() { return (SoundEvent**)mc_link::note_bd_10SoundEvent; }
	static SoundEvent** getNote_bassattack() { return (SoundEvent**)mc_link::note_bassattack_10SoundEvent; }
	static SoundEvent** getNote_harp() { return (SoundEvent**)mc_link::note_harp_10SoundEvent; }
	static SoundEvent** getNote_hat() { return (SoundEvent**)mc_link::note_hat_10SoundEvent; }
	static SoundEvent** getNote_pling() { return (SoundEvent**)mc_link::note_pling_10SoundEvent; }
	static SoundEvent** getRandom_click_duplicate3() { return (SoundEvent**)mc_link::random_click_duplicate3_10SoundEvent; }
	static SoundEvent** getNote_snare() { return (SoundEvent**)mc_link::note_snare_10SoundEvent; }
	static SoundEvent** getRandom_breath() { return (SoundEvent**)mc_link::random_breath_10SoundEvent; }
	static SoundEvent** getRandom_break() { return (SoundEvent**)mc_link::random_break_10SoundEvent; }
	static SoundEvent** getMob_wolf_howl() { return (SoundEvent**)mc_link::mob_wolf_howl_10SoundEvent; }
	static SoundEvent** getMG01_celebration() { return (SoundEvent**)mc_link::MG01_celebration_10SoundEvent; }
	static SoundEvent** getMG01_death() { return (SoundEvent**)mc_link::MG01_death_10SoundEvent; }
	static SoundEvent** getMG01_gracezero() { return (SoundEvent**)mc_link::MG01_gracezero_10SoundEvent; }
	static SoundEvent** getMG01_lobby() { return (SoundEvent**)mc_link::MG01_lobby_10SoundEvent; }
	static SoundEvent** getMG01_lobbyaccent() { return (SoundEvent**)mc_link::MG01_lobbyaccent_10SoundEvent; }
	static SoundEvent** getMG01_lobbyzero() { return (SoundEvent**)mc_link::MG01_lobbyzero_10SoundEvent; }
	static SoundEvent** getMG01_gamestart() { return (SoundEvent**)mc_link::MG01_gamestart_10SoundEvent; }
	static SoundEvent** getMG02_gamestart() { return (SoundEvent**)mc_link::MG02_gamestart_10SoundEvent; }
	static SoundEvent** getMG03_emeraldPointTick() { return (SoundEvent**)mc_link::MG03_emeraldPointTick_10SoundEvent; }
	static SoundEvent** getBlock_note_xylophone() { return (SoundEvent**)mc_link::block_note_xylophone_10SoundEvent; }
	static SoundEvent** getBlock_note_bell() { return (SoundEvent**)mc_link::block_note_bell_10SoundEvent; }
	static SoundEvent** getBlock_note_chime() { return (SoundEvent**)mc_link::block_note_chime_10SoundEvent; }
	static SoundEvent** getBlock_note_flute() { return (SoundEvent**)mc_link::block_note_flute_10SoundEvent; }
	static SoundEvent** getBlock_note_guitar() { return (SoundEvent**)mc_link::block_note_guitar_10SoundEvent; }
	static SoundEvent** getItem_trident_riptide2() { return (SoundEvent**)mc_link::item_trident_riptide2_10SoundEvent; }

	static void InitSoundEventInstances()
	{
		const int minSoundEventInstances = 0x109C6158;
		const int maxSoundEventInstances = 0x109C6C18;

		soundEvents = new std::vector<SoundEvent*>();
		
		for(int i = 0; minSoundEventInstances + i * sizeof(int) < maxSoundEventInstances; i++)
		{
			int currentSoundEventInstance = minSoundEventInstances + i * sizeof(int);

            if(!*(int*)currentSoundEventInstance) continue;
			soundEvents->emplace_back(*(SoundEvent**)currentSoundEventInstance);
        }
	}

	static SoundEvent *byStrId(const char *id)
	{
		SoundEvent *result{nullptr};
		if(!soundEvents) InitSoundEventInstances();
		for(auto soundEvent : *soundEvents)
		{
			if(UCS2ToUTF8(soundEvent->name.c_str()) == id) result = soundEvent;
		}
		return result;
	}
	static SoundEvent *byIndex(int index)
	{
		if(!soundEvents) InitSoundEventInstances();
		if(index > int(soundEvents->size()) - 1) return nullptr;
		return (*soundEvents)[index];
	}

	static float getNoteBlockPitch(int count) {
        switch (count) {
        case 0:
            return 0.5f;
        case 12:
            return 1.0f;
        default:
            return std::pow(2.0f, (-12.0f + float(count)) / 12.0f);
        };
    }

};
MC_CHECK_SIZE(SoundEvent, 0x2C);
}
