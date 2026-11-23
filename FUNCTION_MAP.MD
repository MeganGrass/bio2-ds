# bio2-ds .text Region Map

Every byte of the main EXE's `.text` section, mapped to its owning function/object and source. Two discs are covered: disc 1 (Leon, `SLUS_007.48`) and disc 2 (Claire, `SLUS_007.56`). All paths are relative to the project root.

- Disc 1: `.text` is `0x800128C4`-`0x800988A4` (548832 bytes). Disc 2: `.text` is `0x800128C4`-`0x8009885C` (548760 bytes, 72 bytes shorter).
- The *Address (Disc 1)* and *Address (Disc 2)* columns are taken from the link maps of `make` and `make DISC=2`. *Length* is the disc 1 size; where disc 2 differs the disc 2 size is given in parentheses (`Init_global`, `Pl_weapon_ch`, `Status_init_m`, `Status`, `St_init00`). The SDK region is identical on both discs, only shifted by -72 bytes.
- Game code (disc 1 `0x800128C4`-`0x80078400`, 416572 bytes; disc 2 `0x800128C4`-`0x800783B8`, 416500 bytes): decompiled C/ASM source in `Bio2/prog`.
- SDK region (disc 1 `0x80078400`-`0x800988A4`, disc 2 `0x800783B8`-`0x8009885C`; 132260 bytes on both): PSY-Q SDK code, resolved to the specific stock library/version, this project's own custom-built SDK pieces, or hand-reconstructed source in `Bio2\lib` (marked `unknown/custom` in the Version column).
- Unresolved: 364 bytes (0.066 percent of the whole region) -- see Known Gaps below.

Verified against the retail executables of both discs, not assumed.

## Known gaps (unresolved residue)

| Address (Disc 1) | Address (Disc 2) | Length | Context | Note |
|---|---|---|---|---|
| `80092D00` | `80092CB8` | 348 | (+0x19fc within SetDrawEnv) | no stock PSY-Q object (any of 15 archived versions, 2.0-4.6), custom archive, or Bio2/lib source reproduces this span |
| `80098894` | `8009884C` | 16 | (unlabeled tail, within memset) | no stock PSY-Q object (any of 15 archived versions, 2.0-4.6), custom archive, or Bio2/lib source reproduces this span |

## Full map

| Address (Disc 1) | Address (Disc 2) | Length | Name | Source | Version |
|---|---|---|---|---|---|
| `800128C4` | `800128C4` | 192 | Cd_init | Bio2/prog/CD.C | n/a |
| `80012984` | `80012984` | 48 | Cd_system_control | Bio2/prog/CD.C | n/a |
| `800129B4` | `800129B4` | 632 | Xa_play | Bio2/prog/CD.C | n/a |
| `80012C2C` | `80012C2C` | 60 | Xa_error | Bio2/prog/CD.C | n/a |
| `80012C68` | `80012C68` | 60 | Xa_control | Bio2/prog/CD.C | n/a |
| `80012CA4` | `80012CA4` | 52 | Xa_control_stop | Bio2/prog/CD.C | n/a |
| `80012CD8` | `80012CD8` | 88 | Xa_control_init | Bio2/prog/CD.C | n/a |
| `80012D30` | `80012D30` | 152 | Xa_seek | Bio2/prog/CD.C | n/a |
| `80012DC8` | `80012DC8` | 168 | Xa_ready_cb | Bio2/prog/CD.C | n/a |
| `80012E70` | `80012E70` | 216 | Xa_control_play | Bio2/prog/CD.C | n/a |
| `80012F48` | `80012F48` | 112 | Xa_control_end | Bio2/prog/CD.C | n/a |
| `80012FB8` | `80012FB8` | 760 | Cd_read | Bio2/prog/CD.C | n/a |
| `800132B0` | `800132B0` | 1124 | Cd_read_s | Bio2/prog/CD.C | n/a |
| `80013714` | `80013714` | 88 | Cd_cdsync_cb | Bio2/prog/CD.C | n/a |
| `8001376C` | `8001376C` | 784 | Cd_ready_cb | Bio2/prog/CD.C | n/a |
| `80013A7C` | `80013A7C` | 76 | Cd_set_stereo | Bio2/prog/CD.C | n/a |
| `80013AC8` | `80013AC8` | 132 | Set_volume | Bio2/prog/CD.C | n/a |
| `80013B4C` | `80013B4C` | 120 | Change_volume | Bio2/prog/CD.C | n/a |
| `80013BC4` | `80013BC4` | 88 | Door_main | Bio2/prog/DOOR.C | n/a |
| `80013C1C` | `80013C1C` | 664 | Door_init | Bio2/prog/DOOR.C | n/a |
| `80013EB4` | `80013EB4` | 420 | Door_move | Bio2/prog/DOOR.C | n/a |
| `80014058` | `80014058` | 292 | Door_scheduler_main | Bio2/prog/DOOR.C | n/a |
| `8001417C` | `8001417C` | 1296 | Door_exit | Bio2/prog/DOOR.C | n/a |
| `8001468C` | `8001468C` | 1204 | DoorSort | Bio2/prog/DOOR.C | n/a |
| `80014B40` | `80014B40` | 100 | Door_model_init | Bio2/prog/DOOR.C | n/a |
| `80014BA4` | `80014BA4` | 300 | Door_model_set | Bio2/prog/DOOR.C | n/a |
| `80014CD0` | `80014CD0` | 916 | Door_snd_trans | Bio2/prog/DOOR.C | n/a |
| `80015064` | `80015064` | 196 | Door_texture_load | Bio2/prog/DOOR.C | n/a |
| `80015128` | `80015128` | 344 | Bgm_unlock_ck | Bio2/prog/DOOR.C | n/a |
| `80015280` | `80015280` | 72 | Hani_ck | Bio2/prog/EM_SUB.C | n/a |
| `800152C8` | `800152C8` | 136 | Add_speedXZ | Bio2/prog/EM_SUB.C | n/a |
| `80015350` | `80015350` | 164 | Add_speedXYZ | Bio2/prog/EM_SUB.C | n/a |
| `800153F4` | `800153F4` | 184 | Add_speedXYZsuper | Bio2/prog/EM_SUB.C | n/a |
| `800154AC` | `800154AC` | 172 | Direction_ck | Bio2/prog/EM_SUB.C | n/a |
| `80015558` | `80015558` | 188 | Goto00 | Bio2/prog/EM_SUB.C | n/a |
| `80015614` | `80015614` | 136 | Goto00_ck | Bio2/prog/EM_SUB.C | n/a |
| `8001569C` | `8001569C` | 120 | Goto01 | Bio2/prog/EM_SUB.C | n/a |
| `80015714` | `80015714` | 68 | Goto01_ck | Bio2/prog/EM_SUB.C | n/a |
| `80015758` | `80015758` | 124 | Dir_pos_ck | Bio2/prog/EM_SUB.C | n/a |
| `800157D4` | `800157D4` | 96 | L_pos_ckXZ | Bio2/prog/EM_SUB.C | n/a |
| `80015834` | `80015834` | 220 | L_pos_ckXZM | Bio2/prog/EM_SUB.C | n/a |
| `80015910` | `80015910` | 32 | Cdir_ck | Bio2/prog/EM_SUB.C | n/a |
| `80015930` | `80015930` | 92 | Cdir_ck2 | Bio2/prog/EM_SUB.C | n/a |
| `8001598C` | `8001598C` | 24 | Gacha_ch | Bio2/prog/EM_SUB.C | n/a |
| `800159A4` | `800159A4` | 496 | Sikai_ck | Bio2/prog/EM_SUB.C | n/a |
| `80015B94` | `80015B94` | 292 | Set_base_pos | Bio2/prog/EM_SUB.C | n/a |
| `80015CB8` | `80015CB8` | 248 | Null_pos_set | Bio2/prog/EM_SUB.C | n/a |
| `80015DB0` | `80015DB0` | 204 | get_null_pos | Bio2/prog/EM_SUB.C | n/a |
| `80015E7C` | `80015E7C` | 364 | Spd_get | Bio2/prog/EM_SUB.C | n/a |
| `80015FE8` | `80015FE8` | 64 | Rnd | Bio2/prog/EM_SUB.C | n/a |
| `80016028` | `80016028` | 64 | Em_seq_sound | Bio2/prog/EM_SUB.C | n/a |
| `80016068` | `80016068` | 408 | Tex_Ani_move | Bio2/prog/EM_SUB.C | n/a |
| `80016200` | `80016200` | 316 | Foot_set_pl | Bio2/prog/EM_SUB.C | n/a |
| `8001633C` | `8001633C` | 288 | Kage_work_init | Bio2/prog/EM_SUB.C | n/a |
| `8001645C` | `8001645C` | 36 | Kage_work9_init | Bio2/prog/EM_SUB.C | n/a |
| `80016480` | `80016480` | 188 | Kage_work_set | Bio2/prog/EM_SUB.C | n/a |
| `8001653C` | `8001653C` | 888 | Kage_work9_set | Bio2/prog/EM_SUB.C | n/a |
| `800168B4` | `800168B4` | 232 | MulKage | Bio2/prog/EM_SUB.C | n/a |
| `8001699C` | `8001699C` | 632 | Kage_work_sort | Bio2/prog/EM_SUB.C | n/a |
| `80016C14` | `80016C14` | 976 | Kage_work9_sort | Bio2/prog/EM_SUB.C | n/a |
| `80016FE4` | `80016FE4` | 40 | Kage_work_color_set | Bio2/prog/EM_SUB.C | n/a |
| `8001700C` | `8001700C` | 72 | Kage_work9_color_set | Bio2/prog/EM_SUB.C | n/a |
| `80017054` | `80017054` | 380 | Texture_Move | Bio2/prog/EM_SUB.C | n/a |
| `800171D0` | `800171D0` | 296 | Texture_Move_GT3 | Bio2/prog/EM_SUB.C | n/a |
| `800172F8` | `800172F8` | 356 | Texture_Move_GT4 | Bio2/prog/EM_SUB.C | n/a |
| `8001745C` | `8001745C` | 868 | Texture_Move_GT4_up | Bio2/prog/EM_SUB.C | n/a |
| `800177C0` | `800177C0` | 1496 | Rot_neck | Bio2/prog/EM_SUB.C | n/a |
| `80017D98` | `80017D98` | 580 | Rot_neck_em | Bio2/prog/EM_SUB.C | n/a |
| `80017FDC` | `80017FDC` | 560 | Rot_neck_em_n | Bio2/prog/EM_SUB.C | n/a |
| `8001820C` | `8001820C` | 364 | Neck_Dir_ZY | Bio2/prog/EM_SUB.C | n/a |
| `80018378` | `80018378` | 212 | Op_PartsSort00 | Bio2/prog/EM_SUB.C | n/a |
| `8001844C` | `8001844C` | 508 | Op_PartsSort05 | Bio2/prog/EM_SUB.C | n/a |
| `80018648` | `80018648` | 224 | Op_PartsSort06 | Bio2/prog/EM_SUB.C | n/a |
| `80018728` | `80018728` | 1440 | Kami_rot05 | Bio2/prog/EM_SUB.C | n/a |
| `80018CC8` | `80018CC8` | 156 | W_rot | Bio2/prog/EM_SUB.C | n/a |
| `80018D64` | `80018D64` | 164 | W_rot_x | Bio2/prog/EM_SUB.C | n/a |
| `80018E08` | `80018E08` | 424 | Rbj_set | Bio2/prog/EM_SUB.C | n/a |
| `80018FB0` | `80018FB0` | 116 | Em_dead_flg_on | Bio2/prog/EM_SUB.C | n/a |
| `80019024` | `80019024` | 156 | Aida_Jh_init | Bio2/prog/EM_SUB.C | n/a |
| `800190C0` | `800190C0` | 768 | Aida_Jh_move | Bio2/prog/EM_SUB.C | n/a |
| `800193C0` | `800193C0` | 48 | Kg_Jh_init | Bio2/prog/EM_SUB.C | n/a |
| `800193F0` | `800193F0` | 80 | Kg_Jh_move | Bio2/prog/EM_SUB.C | n/a |
| `80019440` | `80019440` | 48 | Pl_jh_init | Bio2/prog/EM_SUB.C | n/a |
| `80019470` | `80019470` | 440 | Pl_jh_move | Bio2/prog/EM_SUB.C | n/a |
| `80019628` | `80019628` | 460 | Jh_set | Bio2/prog/EM_SUB.C | n/a |
| `800197F4` | `800197F4` | 840 | MulJh | Bio2/prog/EM_SUB.C | n/a |
| `80019B3C` | `80019B3C` | 404 | Aida_Jh_sort | Bio2/prog/EM_SUB.C | n/a |
| `80019CD0` | `80019CD0` | 1040 | Jh_sort | Bio2/prog/EM_SUB.C | n/a |
| `8001A0E0` | `8001A0E0` | 256 | Approach | Bio2/prog/EM_SUB2.C | n/a |
| `8001A1E0` | `8001A1E0` | 96 | Approach_one | Bio2/prog/EM_SUB2.C | n/a |
| `8001A240` | `8001A240` | 100 | Mot_play | Bio2/prog/EM_SUB2.C | n/a |
| `8001A2A4` | `8001A2A4` | 100 | Mot_play2 | Bio2/prog/EM_SUB2.C | n/a |
| `8001A308` | `8001A308` | 40 | Mot_play_init | Bio2/prog/EM_SUB2.C | n/a |
| `8001A330` | `8001A330` | 184 | Mot_play_sp | Bio2/prog/EM_SUB2.C | n/a |
| `8001A3E8` | `8001A3E8` | 184 | Mot_play2_sp | Bio2/prog/EM_SUB2.C | n/a |
| `8001A4A0` | `8001A4A0` | 184 | Mot_play2_spxz | Bio2/prog/EM_SUB2.C | n/a |
| `8001A558` | `8001A558` | 52 | Em_init_super | Bio2/prog/EM_SUB2.C | n/a |
| `8001A58C` | `8001A58C` | 52 | Branch | Bio2/prog/EM_SUB2.C | n/a |
| `8001A5C0` | `8001A5C0` | 132 | Ck_em_id | Bio2/prog/EM_SUB2.C | n/a |
| `8001A644` | `8001A644` | 532 | Goto00_super | Bio2/prog/EM_SUB2.C | n/a |
| `8001A858` | `8001A858` | 356 | Goto01_super | Bio2/prog/EM_SUB2.C | n/a |
| `8001A9BC` | `8001A9BC` | 124 | Get_parts_world_dir | Bio2/prog/EM_SUB2.C | n/a |
| `8001AA38` | `8001AA38` | 104 | Enemy_work_set | Bio2/prog/EM_SET.C | n/a |
| `8001AAA0` | `8001AAA0` | 8 | Em_set | Bio2/prog/EM_SET.C | n/a |
| `8001AAA8` | `8001AAA8` | 660 | Emd_load | Bio2/prog/EM_SET.C | n/a |
| `8001AD3C` | `8001AD3C` | 1300 | Set_enemy_work | Bio2/prog/EM_SET.C | n/a |
| `8001B250` | `8001B250` | 36 | Kill_enemy_work | Bio2/prog/EM_SET.C | n/a |
| `8001B274` | `8001B274` | 1180 | Em_move_tbl_set | Bio2/prog/EM_SET.C | n/a |
| `8001B710` | `8001B710` | 548 | Em_bin_load | Bio2/prog/EM_SET.C | n/a |
| `8001B934` | `8001B934` | 392 | Emd_load_file | Bio2/prog/EM_SET.C | n/a |
| `8001BABC` | `8001BABC` | 232 | Esp_init_C | Bio2/prog/ESP.C | n/a |
| `8001BBA4` | `8001BBA4` | 252 | Esp_init_R | Bio2/prog/ESP.C | n/a |
| `8001BCA0` | `8001BCA0` | 624 | Esp_data_set0 | Bio2/prog/ESP.C | n/a |
| `8001BF10` | `8001BF10` | 788 | Esp_call | Bio2/prog/ESP.C | n/a |
| `8001C224` | `8001C224` | 840 | Esp_call3D | Bio2/prog/ESP.C | n/a |
| `8001C56C` | `8001C56C` | 856 | Esp_call3D2 | Bio2/prog/ESP.C | n/a |
| `8001C8C4` | `8001C8C4` | 804 | Esp_call2 | Bio2/prog/ESP.C | n/a |
| `8001CBE8` | `8001CBE8` | 788 | Esp_call3 | Bio2/prog/ESP.C | n/a |
| `8001CEFC` | `8001CEFC` | 192 | Esp_kill | Bio2/prog/ESP.C | n/a |
| `8001CFBC` | `8001CFBC` | 64 | Esp_kill2 | Bio2/prog/ESP.C | n/a |
| `8001CFFC` | `8001CFFC` | 128 | Esp_die | Bio2/prog/ESP.C | n/a |
| `8001D07C` | `8001D07C` | 48 | Esp_kill_all | Bio2/prog/ESP.C | n/a |
| `8001D0AC` | `8001D0AC` | 176 | Esp_ctrl | Bio2/prog/ESP.C | n/a |
| `8001D15C` | `8001D15C` | 36 | Esp_ctrl2 | Bio2/prog/ESP.C | n/a |
| `8001D180` | `8001D180` | 192 | Esp_ctrl3 | Bio2/prog/ESP.C | n/a |
| `8001D240` | `8001D240` | 192 | Esp_ctrl4 | Bio2/prog/ESP.C | n/a |
| `8001D300` | `8001D300` | 908 | Esp_move | Bio2/prog/ESP.C | n/a |
| `8001D68C` | `8001D68C` | 520 | Esp_pos | Bio2/prog/ESP.C | n/a |
| `8001D894` | `8001D894` | 916 | Esp_pos_matrix | Bio2/prog/ESP.C | n/a |
| `8001DC28` | `8001DC28` | 8 | Esp_00 | Bio2/prog/ESP_R.C | n/a |
| `8001DC30` | `8001DC30` | 252 | Esp_01 | Bio2/prog/ESP_R.C | n/a |
| `8001DD2C` | `8001DD2C` | 348 | Esp_02 | Bio2/prog/ESP_R.C | n/a |
| `8001DE88` | `8001DE88` | 200 | Esp_03 | Bio2/prog/ESP_R.C | n/a |
| `8001DF50` | `8001DF50` | 64 | Esp_04 | Bio2/prog/ESP_R.C | n/a |
| `8001DF90` | `8001DF90` | 396 | Esp_05 | Bio2/prog/ESP_R.C | n/a |
| `8001E11C` | `8001E11C` | 56 | Esp_06 | Bio2/prog/ESP_R.C | n/a |
| `8001E154` | `8001E154` | 172 | Esp_07 | Bio2/prog/ESP_R.C | n/a |
| `8001E200` | `8001E200` | 400 | Esp_08 | Bio2/prog/ESP_R.C | n/a |
| `8001E390` | `8001E390` | 52 | Esp_09 | Bio2/prog/ESP_R.C | n/a |
| `8001E3C4` | `8001E3C4` | 240 | Esp_0a | Bio2/prog/ESP_R.C | n/a |
| `8001E4B4` | `8001E4B4` | 388 | Esp_0b | Bio2/prog/ESP_R.C | n/a |
| `8001E638` | `8001E638` | 608 | Esp_0c | Bio2/prog/ESP_R.C | n/a |
| `8001E898` | `8001E898` | 24 | Esp_0d | Bio2/prog/ESP_R.C | n/a |
| `8001E8B0` | `8001E8B0` | 1260 | Esp_0e | Bio2/prog/ESP_R.C | n/a |
| `8001ED9C` | `8001ED9C` | 908 | Esp_0f | Bio2/prog/ESP_R.C | n/a |
| `8001F128` | `8001F128` | 112 | Esp_10 | Bio2/prog/ESP_R.C | n/a |
| `8001F198` | `8001F198` | 264 | Esp_11 | Bio2/prog/ESP_R.C | n/a |
| `8001F2A0` | `8001F2A0` | 32 | Esp_12 | Bio2/prog/ESP_R.C | n/a |
| `8001F2C0` | `8001F2C0` | 624 | Esp_13 | Bio2/prog/ESP_R.C | n/a |
| `8001F530` | `8001F530` | 116 | Esp_14 | Bio2/prog/ESP_R.C | n/a |
| `8001F5A4` | `8001F5A4` | 144 | Esp_15 | Bio2/prog/ESP_R.C | n/a |
| `8001F634` | `8001F634` | 112 | Esp_16 | Bio2/prog/ESP_R.C | n/a |
| `8001F6A4` | `8001F6A4` | 60 | Esp_17 | Bio2/prog/ESP_R.C | n/a |
| `8001F6E0` | `8001F6E0` | 808 | Esp_18 | Bio2/prog/ESP_R.C | n/a |
| `8001FA08` | `8001FA08` | 100 | Esp_19 | Bio2/prog/ESP_R.C | n/a |
| `8001FA6C` | `8001FA6C` | 48 | Esp_1a | Bio2/prog/ESP_R.C | n/a |
| `8001FA9C` | `8001FA9C` | 308 | Esp_1b | Bio2/prog/ESP_R.C | n/a |
| `8001FBD0` | `8001FBD0` | 396 | Esp_1c | Bio2/prog/ESP_R.C | n/a |
| `8001FD5C` | `8001FD5C` | 368 | Esp_1d | Bio2/prog/ESP_R.C | n/a |
| `8001FECC` | `8001FECC` | 204 | Esp_1e | Bio2/prog/ESP_R.C | n/a |
| `8001FF98` | `8001FF98` | 280 | Esp_1f | Bio2/prog/ESP_R.C | n/a |
| `800200B0` | `800200B0` | 488 | Esp_20 | Bio2/prog/ESP_R.C | n/a |
| `80020298` | `80020298` | 204 | Esp_21 | Bio2/prog/ESP_R.C | n/a |
| `80020364` | `80020364` | 404 | Esp_22 | Bio2/prog/ESP_R.C | n/a |
| `800204F8` | `800204F8` | 24 | Esp_23 | Bio2/prog/ESP_R.C | n/a |
| `80020510` | `80020510` | 336 | Esp_24 | Bio2/prog/ESP_R.C | n/a |
| `80020660` | `80020660` | 128 | Esp_25 | Bio2/prog/ESP_R.C | n/a |
| `800206E0` | `800206E0` | 28 | Esp_26 | Bio2/prog/ESP_R.C | n/a |
| `800206FC` | `800206FC` | 92 | Esp_27 | Bio2/prog/ESP_R.C | n/a |
| `80020758` | `80020758` | 140 | Esp_28 | Bio2/prog/ESP_R.C | n/a |
| `800207E4` | `800207E4` | 212 | Esp_29 | Bio2/prog/ESP_R.C | n/a |
| `800208B8` | `800208B8` | 152 | Esp_2a | Bio2/prog/ESP_R.C | n/a |
| `80020950` | `80020950` | 124 | Esp_2b | Bio2/prog/ESP_R.C | n/a |
| `800209CC` | `800209CC` | 240 | Esp_2c | Bio2/prog/ESP_R.C | n/a |
| `80020ABC` | `80020ABC` | 164 | Esp_2d | Bio2/prog/ESP_R.C | n/a |
| `80020B60` | `80020B60` | 220 | Esp_2e | Bio2/prog/ESP_R.C | n/a |
| `80020C3C` | `80020C3C` | 768 | Esp_2f | Bio2/prog/ESP_R.C | n/a |
| `80020F3C` | `80020F3C` | 1676 | Esp_30 | Bio2/prog/ESP_R.C | n/a |
| `800215C8` | `800215C8` | 936 | Esp_31 | Bio2/prog/ESP_R.C | n/a |
| `80021970` | `80021970` | 68 | Esp_32 | Bio2/prog/ESP_R.C | n/a |
| `800219B4` | `800219B4` | 148 | Esp_33 | Bio2/prog/ESP_R.C | n/a |
| `80021A48` | `80021A48` | 184 | Esp_34 | Bio2/prog/ESP_R.C | n/a |
| `80021B00` | `80021B00` | 484 | Esp_35 | Bio2/prog/ESP_R.C | n/a |
| `80021CE4` | `80021CE4` | 64 | Esp_36 | Bio2/prog/ESP_R.C | n/a |
| `80021D24` | `80021D24` | 240 | Esp_37 | Bio2/prog/ESP_R.C | n/a |
| `80021E14` | `80021E14` | 640 | Esp_38 | Bio2/prog/ESP_R.C | n/a |
| `80022094` | `80022094` | 448 | Esp_39 | Bio2/prog/ESP_R.C | n/a |
| `80022254` | `80022254` | 420 | Esp_3a | Bio2/prog/ESP_R.C | n/a |
| `800223F8` | `800223F8` | 92 | Esp_3b | Bio2/prog/ESP_R.C | n/a |
| `80022454` | `80022454` | 32 | Esp_3c | Bio2/prog/ESP_R.C | n/a |
| `80022474` | `80022474` | 248 | Esp_3d | Bio2/prog/ESP_R.C | n/a |
| `8002256C` | `8002256C` | 320 | Esp_3e | Bio2/prog/ESP_R.C | n/a |
| `800226AC` | `800226AC` | 124 | Esp_3f | Bio2/prog/ESP_R.C | n/a |
| `80022728` | `80022728` | 76 | Esp_40 | Bio2/prog/ESP_R.C | n/a |
| `80022774` | `80022774` | 356 | Esp_41 | Bio2/prog/ESP_R.C | n/a |
| `800228D8` | `800228D8` | 268 | Esp_42 | Bio2/prog/ESP_R.C | n/a |
| `800229E4` | `800229E4` | 216 | Esp_43 | Bio2/prog/ESP_R.C | n/a |
| `80022ABC` | `80022ABC` | 1024 | Esp_44 | Bio2/prog/ESP_R.C | n/a |
| `80022EBC` | `80022EBC` | 840 | Esp_45 | Bio2/prog/ESP_R.C | n/a |
| `80023204` | `80023204` | 848 | Esp_46 | Bio2/prog/ESP_R.C | n/a |
| `80023554` | `80023554` | 488 | Esp_47 | Bio2/prog/ESP_R.C | n/a |
| `8002373C` | `8002373C` | 320 | Esp_48 | Bio2/prog/ESP_R.C | n/a |
| `8002387C` | `8002387C` | 104 | Esp_49 | Bio2/prog/ESP_R.C | n/a |
| `800238E4` | `800238E4` | 224 | Esp_4a | Bio2/prog/ESP_R.C | n/a |
| `800239C4` | `800239C4` | 464 | Esp_4b | Bio2/prog/ESP_R.C | n/a |
| `80023B94` | `80023B94` | 220 | Esp_4c | Bio2/prog/ESP_R.C | n/a |
| `80023C70` | `80023C70` | 1368 | Esp_4d | Bio2/prog/ESP_R.C | n/a |
| `800241C8` | `800241C8` | 388 | Esp_4e | Bio2/prog/ESP_R.C | n/a |
| `8002434C` | `8002434C` | 496 | Esp_4f | Bio2/prog/ESP_R.C | n/a |
| `8002453C` | `8002453C` | 428 | Esp_50 | Bio2/prog/ESP_R.C | n/a |
| `800246E8` | `800246E8` | 304 | Esp_51 | Bio2/prog/ESP_R.C | n/a |
| `80024818` | `80024818` | 2720 | Esp_52 | Bio2/prog/ESP_R.C | n/a |
| `800252B8` | `800252B8` | 144 | Esp_53 | Bio2/prog/ESP_R.C | n/a |
| `80025348` | `80025348` | 84 | Esp_54 | Bio2/prog/ESP_R.C | n/a |
| `8002539C` | `8002539C` | 108 | Esp_55 | Bio2/prog/ESP_R.C | n/a |
| `80025408` | `80025408` | 564 | Esp_56 | Bio2/prog/ESP_R.C | n/a |
| `8002563C` | `8002563C` | 280 | Esp_57 | Bio2/prog/ESP_R.C | n/a |
| `80025754` | `80025754` | 8 | Esp_58 | Bio2/prog/ESP_R.C | n/a |
| `8002575C` | `8002575C` | 8 | Esp_59 | Bio2/prog/ESP_R.C | n/a |
| `80025764` | `80025764` | 8 | Esp_5a | Bio2/prog/ESP_R.C | n/a |
| `8002576C` | `8002576C` | 8 | Esp_5b | Bio2/prog/ESP_R.C | n/a |
| `80025774` | `80025774` | 8 | Esp_5c | Bio2/prog/ESP_R.C | n/a |
| `8002577C` | `8002577C` | 8 | Esp_5d | Bio2/prog/ESP_R.C | n/a |
| `80025784` | `80025784` | 8 | Esp_5e | Bio2/prog/ESP_R.C | n/a |
| `8002578C` | `8002578C` | 8 | Esp_5f | Bio2/prog/ESP_R.C | n/a |
| `80025794` | `80025794` | 5016 | Game_loop | Bio2/prog/GAME.C | n/a |
| `80026B2C` | `80026B2C` | 80 | Game_pad_wait_task | Bio2/prog/GAME.C | n/a |
| `80026B7C` | `80026B7C` | 860 | Set_door | Bio2/prog/GAME.C | n/a |
| `80026ED8` | `80026ED8` | 532 | Gun_light_set | Bio2/prog/GAME.C | n/a |
| `800270EC` | `800270EC` | 116 | Gun_light_reset | Bio2/prog/GAME.C | n/a |
| `80027160` | `80027160` | 724 | Joint_trans2 | Bio2/prog/JOINT.C | n/a |
| `80027434` | `80027434` | 1976 | ko_joint_trans2 | Bio2/prog/JOINT.C | n/a |
| `80027BEC` | `80027BEC` | 464 | SortGT3_neo | Bio2/prog/JOINT.C | n/a |
| `80027DBC` | `80027DBC` | 564 | SortGT4_neo | Bio2/prog/JOINT.C | n/a |
| `80027FF0` | `80027FF0` | 820 | ko_joint_trans3 | Bio2/prog/JOINT.C | n/a |
| `80028324` | `80028324` | 68 | PartsWork_set | Bio2/prog/JOINT.C | n/a |
| `80028368` | `80028368` | 736 | PartsWork_link | Bio2/prog/JOINT.C | n/a |
| `80028648` | `80028648` | 332 | Init_Parts_work | Bio2/prog/JOINT.C | n/a |
| `80028794` | `80028794` | 544 | Parts_work_kan_init | Bio2/prog/JOINT.C | n/a |
| `800289B4` | `800289B4` | 112 | Mem_ck_Parts_work | Bio2/prog/JOINT.C | n/a |
| `80028A24` | `80028A24` | 180 | Joint_pos_trans | Bio2/prog/JOINT.C | n/a |
| `80028AD8` | `80028AD8` | 724 | Parts_down | Bio2/prog/JOINT.C | n/a |
| `80028DAC` | `80028DAC` | 248 | Parts_bomb | Bio2/prog/JOINT.C | n/a |
| `80028EA4` | `80028EA4` | 164 | Parts_ryu | Bio2/prog/JOINT.C | n/a |
| `80028F48` | `80028F48` | 472 | HMatrix | Bio2/prog/JOINT.C | n/a |
| `80029120` | `80029120` | 748 | HMatrix1 | Bio2/prog/JOINT.C | n/a |
| `8002940C` | `8002940C` | 400 | Model_color_plus | Bio2/prog/JOINT.C | n/a |
| `8002959C` | `8002959C` | 120 | Joint_move | Bio2/prog/JOINT.C | n/a |
| `80029614` | `80029614` | 1372 | J_seq | Bio2/prog/JOINT.C | n/a |
| `80029B70` | `80029B70` | 292 | hokan_svec | Bio2/prog/JOINT.C | n/a |
| `80029C94` | `80029C94` | 380 | Pl_set_packet | Bio2/prog/JOINT.C | n/a |
| `80029E10` | `80029E10` | 1664 | Joint_move_p | Bio2/prog/JOINT.C | n/a |
| `8002A490` | `8002A490` | 120 | Joint_move2 | Bio2/prog/JOINT.C | n/a |
| `8002A508` | `8002A508` | 1216 | J_seq2 | Bio2/prog/JOINT.C | n/a |
| `8002A9C8` | `8002A9C8` | 96 | Joint_move_skip | Bio2/prog/JOINT.C | n/a |
| `8002AA28` | `8002AA28` | 68 | Scr_effect | Bio2/prog/LINE_SCR.C | n/a |
| `8002AA6C` | `8002AA6C` | 280 | Scr_quake | Bio2/prog/LINE_SCR.C | n/a |
| `8002AB84` | `8002AB84` | 272 | Scr_rasta | Bio2/prog/LINE_SCR.C | n/a |
| `8002AC94` | `8002AC94` | 328 | line_trans | Bio2/prog/LINE_SCR.C | n/a |
| `8002ADDC` | `8002ADDC` | 52 | line_scr_end | Bio2/prog/LINE_SCR.C | n/a |
| `8002AE10` | `8002AE10` | 184 | line_mode_set | Bio2/prog/LINE_SCR.C | n/a |
| `8002AEC8` | `8002AEC8` | 24 | Line_work_init | Bio2/prog/LINE_SCR.C | n/a |
| `8002AEE0` | `8002AEE0` | 1452 | main | Bio2/prog/MAIN.C | n/a |
| `8002B48C` | `8002B48C` | 544 | Init_system | Bio2/prog/MAIN.C | n/a |
| `8002B6AC` | `8002B6AC` | 40 | InitGeom_func | Bio2/prog/MAIN.C | n/a |
| `8002B6D4` | `8002B6D4` | 660 | Init_main | Bio2/prog/MAIN.C | n/a |
| `8002B968` | `8002B968` | 1088 | Swap_Cbuff | Bio2/prog/MAIN.C | n/a |
| `8002BDA8` | `8002BDA8` | 76 | Bg_set_mode | Bio2/prog/MAIN.C | n/a |
| `8002BDF4` | `8002BDF4` | 940 | Bg_draw | Bio2/prog/MAIN.C | n/a |
| `8002C1A0` | `8002C1A0` | 272 | Fade_set | Bio2/prog/MAIN.C | n/a |
| `8002C2B0` | `8002C2B0` | 116 | Fade_adjust | Bio2/prog/MAIN.C | n/a |
| `8002C324` | `8002C324` | 44 | Fade_off | Bio2/prog/MAIN.C | n/a |
| `8002C350` | `8002C350` | 40 | Fade_status | Bio2/prog/MAIN.C | n/a |
| `8002C378` | `8002C378` | 664 | System_trans | Bio2/prog/MAIN.C | n/a |
| `8002C610` | `8002C610` | 164 (disc 2: 192) | Init_global | Bio2/prog/MAIN.C | n/a |
| `8002C6B4` | `8002C6D0` | 248 | Cut_check | Bio2/prog/MAIN.C | n/a |
| `8002C7AC` | `8002C7C8` | 48 | Cut_change | Bio2/prog/MAIN.C | n/a |
| `8002C7DC` | `8002C7F8` | 68 | Ccut_search | Bio2/prog/MAIN.C | n/a |
| `8002C820` | `8002C83C` | 228 | Hit_ck_point4 | Bio2/prog/MAIN.C | n/a |
| `8002C904` | `8002C920` | 72 | Hit_ck_box | Bio2/prog/MAIN.C | n/a |
| `8002C94C` | `8002C968` | 376 | Card_event_set | Bio2/prog/MAIN.C | n/a |
| `8002CAC4` | `8002CAE0` | 256 | Logo | Bio2/prog/MAIN.C | n/a |
| `8002CBC4` | `8002CBE0` | 352 | PresetObjectGT3_neo | Bio2/prog/MD_SUB.C | n/a |
| `8002CD24` | `8002CD40` | 368 | PresetObjectGT4_neo | Bio2/prog/MD_SUB.C | n/a |
| `8002CE94` | `8002CEB0` | 324 | CompM | Bio2/prog/MD_SUB.C | n/a |
| `8002CFD8` | `8002CFF4` | 88 | mapModelingData | Bio2/prog/MD_SUB.C | n/a |
| `8002D030` | `8002D04C` | 184 | MulLMatrix | Bio2/prog/MD_SUB.C | n/a |
| `8002D0E8` | `8002D104` | 348 | SortGT3_lno | Bio2/prog/MD_SUB.C | n/a |
| `8002D244` | `8002D260` | 388 | SortGT4_lno | Bio2/prog/MD_SUB.C | n/a |
| `8002D3C8` | `8002D3E4` | 848 | Bomb_Parts_SortGT3 | Bio2/prog/MD_SUB.C | n/a |
| `8002D718` | `8002D734` | 872 | Bomb_Parts_SortGT4 | Bio2/prog/MD_SUB.C | n/a |
| `8002DA80` | `8002DA9C` | 880 | Ryu_Parts_SortGT3 | Bio2/prog/MD_SUB.C | n/a |
| `8002DDF0` | `8002DE0C` | 964 | Ryu_Parts_SortGT4 | Bio2/prog/MD_SUB.C | n/a |
| `8002E1B4` | `8002E1D0` | 72 | mirror_TMD_GT3 | Bio2/prog/MD_SUB.C | n/a |
| `8002E1FC` | `8002E218` | 68 | mirror_PACKET_GT3 | Bio2/prog/MD_SUB.C | n/a |
| `8002E240` | `8002E25C` | 72 | mirror_TMD_GT4 | Bio2/prog/MD_SUB.C | n/a |
| `8002E288` | `8002E2A4` | 80 | mirror_PACKET_GT4 | Bio2/prog/MD_SUB.C | n/a |
| `8002E2D8` | `8002E2F4` | 544 | Mirror_model_cp | Bio2/prog/MD_SUB.C | n/a |
| `8002E4F8` | `8002E514` | 80 | Init_mirror_weapon | Bio2/prog/MD_SUB.C | n/a |
| `8002E548` | `8002E564` | 576 | Mirror_weapon_cp | Bio2/prog/MD_SUB.C | n/a |
| `8002E788` | `8002E7A4` | 436 | Parts_work_cp | Bio2/prog/MD_SUB.C | n/a |
| `8002E93C` | `8002E958` | 260 | Mirror_view | Bio2/prog/MD_SUB.C | n/a |
| `8002EA40` | `8002EA5C` | 184 | Mirror_in_view | Bio2/prog/MD_SUB.C | n/a |
| `8002EAF8` | `8002EB14` | 376 | Mirror_trans | Bio2/prog/MD_SUB.C | n/a |
| `8002EC70` | `8002EC8C` | 192 | Mirror_parts_view_ck | Bio2/prog/MD_SUB.C | n/a |
| `8002ED30` | `8002ED4C` | 388 | Mirror_matrix_set | Bio2/prog/MD_SUB.C | n/a |
| `8002EEB4` | `8002EED0` | 156 | Late_set | Bio2/prog/MD_SUB.C | n/a |
| `8002EF50` | `8002EF6C` | 844 | Mizu_trans | Bio2/prog/MIZU_SYS.C | n/a |
| `8002F29C` | `8002F2B8` | 352 | Mizu_div_ck | Bio2/prog/MIZU_SYS.C | n/a |
| `8002F3FC` | `8002F418` | 1540 | Mizu_div_main | Bio2/prog/MIZU_SYS.C | n/a |
| `8002FA00` | `8002FA1C` | 40 | Print8 | Bio2/prog/MOJIDISP.C | n/a |
| `8002FA28` | `8002FA44` | 44 | Print14 | Bio2/prog/MOJIDISP.C | n/a |
| `8002FA54` | `8002FA70` | 996 | Print_main | Bio2/prog/MOJIDISP.C | n/a |
| `8002FE38` | `8002FE54` | 1012 | Mess_set | Bio2/prog/MOJIDISP.C | n/a |
| `8003022C` | `80030248` | 80 | Moji_trans_main | Bio2/prog/MOJIDISP.C | n/a |
| `8003027C` | `80030298` | 1480 | Mess_disp | Bio2/prog/MOJIDISP.C | n/a |
| `80030844` | `80030860` | 856 | Branch_disp | Bio2/prog/MOJIDISP.C | n/a |
| `80030B9C` | `80030BB8` | 256 | name_ptr_set | Bio2/prog/MOJIDISP.C | n/a |
| `80030C9C` | `80030CB8` | 980 | mess_trans | Bio2/prog/MOJIDISP.C | n/a |
| `80031070` | `8003108C` | 820 | Name_disp | Bio2/prog/MOJIDISP.C | n/a |
| `800313A4` | `800313C0` | 772 | Mess_print | Bio2/prog/MOJIDISP.C | n/a |
| `800316A8` | `800316C4` | 140 | moji_trans_main | Bio2/prog/MOJIDISP.C | n/a |
| `80031734` | `80031750` | 368 | moji_trans_8 | Bio2/prog/MOJIDISP.C | n/a |
| `800318A4` | `800318C0` | 544 | moji_trans_14 | Bio2/prog/MOJIDISP.C | n/a |
| `80031AC4` | `80031AE0` | 48 | Moji_buff_init | Bio2/prog/MOJIDISP.C | n/a |
| `80031AF4` | `80031B10` | 252 | Moji_init | Bio2/prog/MOJIDISP.C | n/a |
| `80031BF0` | `80031C0C` | 208 | Moji_mode_init | Bio2/prog/MOJIDISP.C | n/a |
| `80031CC0` | `80031CDC` | 204 | Init_scheduler | Bio2/prog/MONITOR.C | n/a |
| `80031D8C` | `80031DA8` | 244 | Scheduler | Bio2/prog/MONITOR.C | n/a |
| `80031E80` | `80031E9C` | 128 | Task_lexecute | Bio2/prog/MONITOR.C | n/a |
| `80031F00` | `80031F1C` | 108 | Task_lchain | Bio2/prog/MONITOR.C | n/a |
| `80031F6C` | `80031F88` | 40 | Task_execute | Bio2/prog/MONITOR.C | n/a |
| `80031F94` | `80031FB0` | 80 | Task_sleep | Bio2/prog/MONITOR.C | n/a |
| `80031FE4` | `80032000` | 76 | Task_exit | Bio2/prog/MONITOR.C | n/a |
| `80032030` | `8003204C` | 92 | Task_kill | Bio2/prog/MONITOR.C | n/a |
| `8003208C` | `800320A8` | 84 | Task_chain | Bio2/prog/MONITOR.C | n/a |
| `800320E0` | `800320FC` | 44 | Task_suspend | Bio2/prog/MONITOR.C | n/a |
| `8003210C` | `80032128` | 44 | Task_signal | Bio2/prog/MONITOR.C | n/a |
| `80032138` | `80032154` | 24 | Task_status | Bio2/prog/MONITOR.C | n/a |
| `80032150` | `8003216C` | 496 | Init_movie_work | Bio2/prog/MOVIE.C | n/a |
| `80032340` | `8003235C` | 2472 | Movie | Bio2/prog/MOVIE.C | n/a |
| `80032CE8` | `80032D04` | 740 | Open_movie | Bio2/prog/MOVIE.C | n/a |
| `80032FCC` | `80032FE8` | 332 | Play_movie | Bio2/prog/MOVIE.C | n/a |
| `80033118` | `80033134` | 1192 | Close_movie | Bio2/prog/MOVIE.C | n/a |
| `800335C0` | `800335DC` | 180 | Door_main_ex | Bio2/prog/DOOR_EX.C | n/a |
| `80033674` | `80033690` | 816 | Door_proc_ex_init | Bio2/prog/DOOR_EX.C | n/a |
| `800339A4` | `800339C0` | 436 | Door_proc_ex_move | Bio2/prog/DOOR_EX.C | n/a |
| `80033B58` | `80033B74` | 432 | Door_proc_ex_end | Bio2/prog/DOOR_EX.C | n/a |
| `80033D08` | `80033D24` | 88 | Door_proc_ex_xa_wait | Bio2/prog/DOOR_EX.C | n/a |
| `80033D60` | `80033D7C` | 1484 | Door_proc_ex_result | Bio2/prog/DOOR_EX.C | n/a |
| `8003432C` | `80034348` | 608 | Door_proc_ex_rcut | Bio2/prog/DOOR_EX.C | n/a |
| `8003458C` | `800345A8` | 836 | Door_proc_ex_Set_View | Bio2/prog/DOOR_EX.C | n/a |
| `800348D0` | `800348EC` | 72 | Door_proc_ex_vcut | Bio2/prog/DOOR_EX.C | n/a |
| `80034918` | `80034934` | 236 | Door_proc_ex_lit | Bio2/prog/DOOR_EX.C | n/a |
| `80034A04` | `80034A20` | 128 | Door_proc_ex_next_set | Bio2/prog/DOOR_EX.C | n/a |
| `80034A84` | `80034AA0` | 292 | Door_proc_ex_snd_load | Bio2/prog/DOOR_EX.C | n/a |
| `80034BA8` | `80034BC4` | 356 | Door_proc_ex_ft4_trans | Bio2/prog/DOOR_EX.C | n/a |
| `80034D0C` | `80034D28` | 1072 | Oba_ck_hit | Bio2/prog/OBA.C | n/a |
| `8003513C` | `80035158` | 412 | Oba_ck_em_at | Bio2/prog/OBA.C | n/a |
| `800352D8` | `800352F4` | 304 | Oba_ck_only | Bio2/prog/OBA.C | n/a |
| `80035408` | `80035424` | 296 | Oba_set_ofs | Bio2/prog/OBA.C | n/a |
| `80035530` | `8003554C` | 148 | Oba_ck_em | Bio2/prog/OBA.C | n/a |
| `800355C4` | `800355E0` | 184 | Oba_ck_em2 | Bio2/prog/OBA.C | n/a |
| `8003567C` | `80035698` | 148 | Sca_ck_em | Bio2/prog/OBA.C | n/a |
| `80035710` | `8003572C` | 200 | Om_init | Bio2/prog/OM.C | n/a |
| `800357D8` | `800357F4` | 280 | Col_chg_init | Bio2/prog/OM.C | n/a |
| `800358F0` | `8003590C` | 164 | Tex_chg_init | Bio2/prog/OM.C | n/a |
| `80035994` | `800359B0` | 316 | Tex_ctr | Bio2/prog/OM.C | n/a |
| `80035AD0` | `80035AEC` | 456 | Col_chg | Bio2/prog/OM.C | n/a |
| `80035C98` | `80035CB4` | 720 | Tex_chg | Bio2/prog/OM.C | n/a |
| `80035F68` | `80035F84` | 1160 | Om_move | Bio2/prog/OM.C | n/a |
| `800363F0` | `8003640C` | 800 | Om_trans | Bio2/prog/OM.C | n/a |
| `80036710` | `8003672C` | 1356 | Om_move_box | Bio2/prog/OM.C | n/a |
| `80036C5C` | `80036C78` | 156 | Om_set_fall_dir | Bio2/prog/OM.C | n/a |
| `80036CF8` | `80036D14` | 312 | Ob_test_load2 | Bio2/prog/OM.C | n/a |
| `80036E30` | `80036E4C` | 132 | Oma_set_ofs | Bio2/prog/OM.C | n/a |
| `80036EB4` | `80036ED0` | 68 | Om_explosion_set | Bio2/prog/OM.C | n/a |
| `80036EF8` | `80036F14` | 864 | Oma_ck_oba | Bio2/prog/OMA.C | n/a |
| `80037258` | `80037274` | 504 | Oma_ck_om | Bio2/prog/OMA.C | n/a |
| `80037450` | `8003746C` | 376 | Oma_ck_front | Bio2/prog/OMA.C | n/a |
| `800375C8` | `800375E4` | 888 | Oma_pl_updown_ck | Bio2/prog/OMA.C | n/a |
| `80037940` | `8003795C` | 1032 | Oma_Spl_updown_ck | Bio2/prog/OMA.C | n/a |
| `80037D48` | `80037D64` | 356 | Oma_front_ck | Bio2/prog/OMA.C | n/a |
| `80037EAC` | `80037EC8` | 180 | Oma_on_check | Bio2/prog/OMA.C | n/a |
| `80037F60` | `80037F7C` | 1796 | Oma_pull | Bio2/prog/OMA.C | n/a |
| `80038664` | `80038680` | 108 | Oma_pull_hosei_x | Bio2/prog/OMA.C | n/a |
| `800386D0` | `800386EC` | 108 | Oma_pull_hosei_z | Bio2/prog/OMA.C | n/a |
| `8003873C` | `80038758` | 220 | Oma_get_on_om | Bio2/prog/OMA.C | n/a |
| `80038818` | `80038834` | 312 | Oma_ob_pull2 | Bio2/prog/OMA.C | n/a |
| `80038950` | `8003896C` | 152 | Omd_in_check | Bio2/prog/OMA.C | n/a |
| `800389E8` | `80038A04` | 176 | Oma_obj_ck_all | Bio2/prog/OMA.C | n/a |
| `80038A98` | `80038AB4` | 236 | Oma_hit_ck_all | Bio2/prog/OMA.C | n/a |
| `80038B84` | `80038BA0` | 56 | Om_Jump_ck | Bio2/prog/OMA.C | n/a |
| `80038BBC` | `80038BD8` | 2216 | Pad_set | Bio2/prog/PAD.C | n/a |
| `80039464` | `80039480` | 24 | Pad_rep_set | Bio2/prog/PAD.C | n/a |
| `8003947C` | `80039498` | 152 | Pad_vib_set0 | Bio2/prog/PAD.C | n/a |
| `80039514` | `80039530` | 164 | Pad_vib_set1 | Bio2/prog/PAD.C | n/a |
| `800395B8` | `800395D4` | 220 | Pad_vib_fade_set | Bio2/prog/PAD.C | n/a |
| `80039694` | `800396B0` | 104 | Pad_vib_init | Bio2/prog/PAD.C | n/a |
| `800396FC` | `80039718` | 188 | SetPadActData | Bio2/prog/PAD.C | n/a |
| `800397B8` | `800397D4` | 44 | Pad_vib_get_free | Bio2/prog/PAD.C | n/a |
| `800397E4` | `80039800` | 52 | Pad_vib_count | Bio2/prog/PAD.C | n/a |
| `80039818` | `80039834` | 148 | Windows | Bio2/prog/PC_SYS.C | n/a |
| `800398AC` | `800398C8` | 644 | Keyboard_Input | Bio2/prog/PC_SYS.C | n/a |
| `80039B30` | `80039B4C` | 88 | Keyboard_set | Bio2/prog/PC_SYS.C | n/a |
| `80039B88` | `80039BA4` | 844 | Keyboard | Bio2/prog/PC_SYS.C | n/a |
| `80039ED4` | `80039EF0` | 352 | Wframe_in_out | Bio2/prog/PC_SYS.C | n/a |
| `8003A034` | `8003A050` | 276 | Wframe_set | Bio2/prog/PC_SYS.C | n/a |
| `8003A148` | `8003A164` | 324 | Wframe_move | Bio2/prog/PC_SYS.C | n/a |
| `8003A28C` | `8003A2A8` | 12 | Get_moji_code | Bio2/prog/PC_SYS.C | n/a |
| `8003A298` | `8003A2B4` | 724 | Cprint | Bio2/prog/PC_SYS.C | n/a |
| `8003A56C` | `8003A588` | 56 | Console_put | Bio2/prog/PC_SYS.C | n/a |
| `8003A5A4` | `8003A5C0` | 196 | Console_roll_up | Bio2/prog/PC_SYS.C | n/a |
| `8003A668` | `8003A684` | 68 | Console_clr | Bio2/prog/PC_SYS.C | n/a |
| `8003A6AC` | `8003A6C8` | 232 | Console_trans | Bio2/prog/PC_SYS.C | n/a |
| `8003A794` | `8003A7B0` | 312 | Sprite_Trans | Bio2/prog/PC_SYS.C | n/a |
| `8003A8CC` | `8003A8E8` | 96 | Set_sp_work | Bio2/prog/PC_SYS.C | n/a |
| `8003A92C` | `8003A948` | 200 | Dr_mode_set | Bio2/prog/PC_SYS.C | n/a |
| `8003A9F4` | `8003AA10` | 2160 | Computer200 | Bio2/prog/PC_EVENT.C | n/a |
| `8003B264` | `8003B280` | 1412 | Computer613 | Bio2/prog/PC_EVENT.C | n/a |
| `8003B7E8` | `8003B804` | 304 | Computer_init | Bio2/prog/PC_EVENT.C | n/a |
| `8003B918` | `8003B934` | 200 | Computer_exit | Bio2/prog/PC_EVENT.C | n/a |
| `8003B9E0` | `8003B9FC` | 272 | Pl_model_set | Bio2/prog/PLAYER.C | n/a |
| `8003BAF0` | `8003BB0C` | 1000 | Player_set | Bio2/prog/PLAYER.C | n/a |
| `8003BED8` | `8003BEF4` | 164 | Pl_before | Bio2/prog/PLAYER.C | n/a |
| `8003BF7C` | `8003BF98` | 48 | Pl_after | Bio2/prog/PLAYER.C | n/a |
| `8003BFAC` | `8003BFC8` | 612 | Player_move | Bio2/prog/PLAYER.C | n/a |
| `8003C210` | `8003C22C` | 876 | Pl_init | Bio2/prog/PLAYER.C | n/a |
| `8003C57C` | `8003C598` | 124 | Pl_move | Bio2/prog/PLAYER.C | n/a |
| `8003C5F8` | `8003C614` | 392 | pl_mv00_pad | Bio2/prog/PLAYER.C | n/a |
| `8003C780` | `8003C79C` | 420 | pl_mv00 | Bio2/prog/PLAYER.C | n/a |
| `8003C924` | `8003C940` | 696 | pl_mv01_pad | Bio2/prog/PLAYER.C | n/a |
| `8003CBDC` | `8003CBF8` | 584 | pl_mv01 | Bio2/prog/PLAYER.C | n/a |
| `8003CE24` | `8003CE40` | 708 | pl_mv02_pad | Bio2/prog/PLAYER.C | n/a |
| `8003D0E8` | `8003D104` | 760 | pl_mv02 | Bio2/prog/PLAYER.C | n/a |
| `8003D3E0` | `8003D3FC` | 532 | pl_mv03_pad | Bio2/prog/PLAYER.C | n/a |
| `8003D5F4` | `8003D610` | 888 | pl_mv03 | Bio2/prog/PLAYER.C | n/a |
| `8003D96C` | `8003D988` | 460 | Lim_dir_ck | Bio2/prog/PLAYER.C | n/a |
| `8003DB38` | `8003DB54` | 528 | Pl_neck | Bio2/prog/PLAYER.C | n/a |
| `8003DD48` | `8003DD64` | 684 | pl_mv04_pad | Bio2/prog/PLAYER.C | n/a |
| `8003DFF4` | `8003E010` | 480 | pl_mv04 | Bio2/prog/PLAYER.C | n/a |
| `8003E1D4` | `8003E1F0` | 8 | pl_mv06_pad | Bio2/prog/PLAYER.C | n/a |
| `8003E1DC` | `8003E1F8` | 312 | pl_mv06 | Bio2/prog/PLAYER.C | n/a |
| `8003E314` | `8003E330` | 8 | pl_mv07_pad | Bio2/prog/PLAYER.C | n/a |
| `8003E31C` | `8003E338` | 1456 | pl_mv07 | Bio2/prog/PLAYER.C | n/a |
| `8003E8CC` | `8003E8E8` | 16 | pl_mv08_pad | Bio2/prog/PLAYER.C | n/a |
| `8003E8DC` | `8003E8F8` | 900 | pl_mv08 | Bio2/prog/PLAYER.C | n/a |
| `8003EC60` | `8003EC7C` | 16 | pl_mv09_pad | Bio2/prog/PLAYER.C | n/a |
| `8003EC70` | `8003EC8C` | 1164 | pl_mv09 | Bio2/prog/PLAYER.C | n/a |
| `8003F0FC` | `8003F118` | 120 | pl_mv0a_pad | Bio2/prog/PLAYER.C | n/a |
| `8003F174` | `8003F190` | 684 | pl_mv0a | Bio2/prog/PLAYER.C | n/a |
| `8003F420` | `8003F43C` | 8 | pl_mv0b_pad | Bio2/prog/PLAYER.C | n/a |
| `8003F428` | `8003F444` | 472 | pl_mv0b | Bio2/prog/PLAYER.C | n/a |
| `8003F600` | `8003F61C` | 88 | Pl_damage | Bio2/prog/PLAYER.C | n/a |
| `8003F658` | `8003F674` | 288 | pl_dm00 | Bio2/prog/PLAYER.C | n/a |
| `8003F778` | `8003F794` | 364 | pl_dm01 | Bio2/prog/PLAYER.C | n/a |
| `8003F8E4` | `8003F900` | 856 | pl_dm02 | Bio2/prog/PLAYER.C | n/a |
| `8003FC3C` | `8003FC58` | 680 | pl_dm03 | Bio2/prog/PLAYER.C | n/a |
| `8003FEE4` | `8003FF00` | 88 | Pl_die | Bio2/prog/PLAYER.C | n/a |
| `8003FF3C` | `8003FF58` | 304 | pl_die00 | Bio2/prog/PLAYER.C | n/a |
| `8004006C` | `80040088` | 100 | Pl_Em_damage | Bio2/prog/PLAYER.C | n/a |
| `800400D0` | `800400EC` | 100 | Pl_Em_die | Bio2/prog/PLAYER.C | n/a |
| `80040134` | `80040150` | 160 | Pl_dead | Bio2/prog/PLAYER.C | n/a |
| `800401D4` | `800401F0` | 288 | Pl_life_down | Bio2/prog/PLAYER.C | n/a |
| `800402F4` | `80040310` | 92 | Pl_life_up | Bio2/prog/PLAYER.C | n/a |
| `80040350` | `8004036C` | 1400 | Pl_view_esp_set | Bio2/prog/PLAYER.C | n/a |
| `800408C8` | `800408E4` | 888 (disc 2: 820) | Pl_weapon_ch | Bio2/prog/PL_WEP.C | n/a |
| `80040C40` | `80040C18` | 8 | Non_init | Bio2/prog/PL_WEP.C | n/a |
| `80040C48` | `80040C20` | 172 | Plw02_init | Bio2/prog/PL_WEP.C | n/a |
| `80040CF4` | `80040CCC` | 116 | Plw09_init | Bio2/prog/PL_WEP.C | n/a |
| `80040D68` | `80040D40` | 372 | Plw0c_init | Bio2/prog/PL_WEP.C | n/a |
| `80040EDC` | `80040EB4` | 128 | Plw0f_init | Bio2/prog/PL_WEP.C | n/a |
| `80040F5C` | `80040F34` | 260 | Plw12_init | Bio2/prog/PL_WEP.C | n/a |
| `80041060` | `80041038` | 40 | Weapon_cls | Bio2/prog/PL_WEP.C | n/a |
| `80041088` | `80041060` | 8 | Init_W_Tool | Bio2/prog/PL_WEP.C | n/a |
| `80041090` | `80041068` | 8 | W_Tool | Bio2/prog/PL_WEP.C | n/a |
| `80041098` | `80041070` | 52 | init_Weapon_at | Bio2/prog/PL_WEP.C | n/a |
| `800410CC` | `800410A4` | 2644 | Weapon_at_ck | Bio2/prog/PL_WEP.C | n/a |
| `80041B20` | `80041AF8` | 452 | Set_MinMax | Bio2/prog/PL_WEP.C | n/a |
| `80041CE4` | `80041CBC` | 532 | Attack_r_ck0 | Bio2/prog/PL_WEP.C | n/a |
| `80041EF8` | `80041ED0` | 588 | Attack_r_ck1 | Bio2/prog/PL_WEP.C | n/a |
| `80042144` | `8004211C` | 548 | Em_ck | Bio2/prog/PL_WEP.C | n/a |
| `80042368` | `80042340` | 264 | Hand_ck | Bio2/prog/PL_WEP.C | n/a |
| `80042470` | `80042448` | 468 | Mag_set | Bio2/prog/PL_WEP.C | n/a |
| `80042644` | `8004261C` | 604 | Mag_down | Bio2/prog/PL_WEP.C | n/a |
| `800428A0` | `80042878` | 44 | G_rot_st | Bio2/prog/PL_WEP.C | n/a |
| `800428CC` | `800428A4` | 176 | G_rot | Bio2/prog/PL_WEP.C | n/a |
| `8004297C` | `80042954` | 68 | Gat_lp_st | Bio2/prog/PL_WEP.C | n/a |
| `800429C0` | `80042998` | 236 | Gat_rot | Bio2/prog/PL_WEP.C | n/a |
| `80042AAC` | `80042A84` | 372 | Pl_water | Bio2/prog/PL_WEP.C | n/a |
| `80042C20` | `80042BF8` | 8 | pl_mv05_pad | Bio2/prog/PL_WEP.C | n/a |
| `80042C28` | `80042C00` | 60 | pl_mv05_w0 | Bio2/prog/PL_WEP.C | n/a |
| `80042C64` | `80042C3C` | 1428 | pl_mv05_w0_t2 | Bio2/prog/PL_WEP.C | n/a |
| `800431F8` | `800431D0` | 56 | pl_mv05_w0_t6 | Bio2/prog/PL_WEP.C | n/a |
| `80043230` | `80043208` | 60 | pl_mv05_w1 | Bio2/prog/PL_WEP.C | n/a |
| `8004326C` | `80043244` | 960 | pl_mv05_w1_t0 | Bio2/prog/PL_WEP.C | n/a |
| `8004362C` | `80043604` | 732 | pl_mv05_w1_t1 | Bio2/prog/PL_WEP.C | n/a |
| `80043908` | `800438E0` | 1064 | pl_mv05_w1_t2 | Bio2/prog/PL_WEP.C | n/a |
| `80043D30` | `80043D08` | 200 | Pl_weapon_vib | Bio2/prog/PL_WEP.C | n/a |
| `80043DF8` | `80043DD0` | 212 | pl_mv05 | Bio2/prog/PL_WEP2.C | n/a |
| `80043ECC` | `80043EA4` | 8 | pl_w01_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `80043ED4` | `80043EAC` | 40 | pl_w02_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `80043EFC` | `80043ED4` | 40 | pl_w03_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `80043F24` | `80043EFC` | 8 | pl_w04_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `80043F2C` | `80043F04` | 40 | pl_w05_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `80043F54` | `80043F2C` | 40 | pl_w06_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `80043F7C` | `80043F54` | 40 | pl_w07_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `80043FA4` | `80043F7C` | 40 | pl_w08_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `80043FCC` | `80043FA4` | 40 | pl_w09_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `80043FF4` | `80043FCC` | 40 | pl_w0a_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `8004401C` | `80043FF4` | 40 | pl_w0b_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `80044044` | `8004401C` | 136 | pl_w0c_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `800440CC` | `800440A4` | 40 | pl_w0d_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `800440F4` | `800440CC` | 8 | pl_w0e_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `800440FC` | `800440D4` | 8 | pl_w0f_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `80044104` | `800440DC` | 8 | pl_w10_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `8004410C` | `800440E4` | 40 | pl_w11_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `80044134` | `8004410C` | 8 | pl_w12_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `8004413C` | `80044114` | 80 | pl_w01_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `8004418C` | `80044164` | 272 | pl_w02_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `8004429C` | `80044274` | 272 | pl_w03_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `800443AC` | `80044384` | 308 | pl_w04_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `800444E0` | `800444B8` | 268 | pl_w05_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `800445EC` | `800445C4` | 324 | pl_w06_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `80044730` | `80044708` | 472 | pl_w07_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `80044908` | `800448E0` | 572 | pl_w08_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `80044B44` | `80044B1C` | 1024 | pl_w09_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `80044F44` | `80044F1C` | 332 | pl_w0a_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `80045090` | `80045068` | 332 | pl_w0b_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `800451DC` | `800451B4` | 80 | pl_w0c_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `8004522C` | `80045204` | 288 | pl_w0d_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `8004534C` | `80045324` | 8 | pl_w0e_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `80045354` | `8004532C` | 332 | pl_w0f_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `800454A0` | `80045478` | 232 | pl_w10_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `80045588` | `80045560` | 192 | pl_w11_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `80045648` | `80045620` | 520 | pl_w12_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `80045850` | `80045828` | 404 | pl_mv05_w1_t3 | Bio2/prog/PL_WEP2.C | n/a |
| `800459E4` | `800459BC` | 340 | pl_mv05_w1_t4 | Bio2/prog/PL_WEP2.C | n/a |
| `80045B38` | `80045B10` | 216 | pl_mv05_w1_t5 | Bio2/prog/PL_WEP2.C | n/a |
| `80045C10` | `80045BE8` | 616 | pl_mv05_sub | Bio2/prog/PL_WEP2.C | n/a |
| `80045E78` | `80045E50` | 564 | pl_bow_init | Bio2/prog/PL_WEP2.C | n/a |
| `800460AC` | `80046084` | 224 | pl_bow_clr | Bio2/prog/PL_WEP2.C | n/a |
| `8004618C` | `80046164` | 376 | Bow_Lim_dir_ck | Bio2/prog/PL_WEP2.C | n/a |
| `80046304` | `800462DC` | 3136 | pl_bow | Bio2/prog/PL_WEP2.C | n/a |
| `80046F44` | `80046F1C` | 84 | Goto_pro | Bio2/prog/PL_WEP2.C | n/a |
| `80046F98` | `80046F70` | 152 | Bow_3D | Bio2/prog/PL_WEP2.C | n/a |
| `80047030` | `80047008` | 144 | Rot_3D | Bio2/prog/PL_WEP2.C | n/a |
| `800470C0` | `80047098` | 1444 | Pos_em_at_ck | Bio2/prog/PL_WEP2.C | n/a |
| `80047664` | `8004763C` | 500 | Pos_pl_at_ck | Bio2/prog/PL_WEP2.C | n/a |
| `80047858` | `80047830` | 324 | Bow_goto_parts_no | Bio2/prog/PL_WEP2.C | n/a |
| `8004799C` | `80047974` | 60 | pl_mv05_w2 | Bio2/prog/PL_WEP2.C | n/a |
| `800479D8` | `800479B0` | 660 | pl_mv05_w2_t1 | Bio2/prog/PL_WEP2.C | n/a |
| `80047C6C` | `80047C44` | 1376 | pl_mv05_w2_t2 | Bio2/prog/PL_WEP2.C | n/a |
| `800481CC` | `800481A4` | 268 | pl_mv05_w2_t4 | Bio2/prog/PL_WEP2.C | n/a |
| `800482D8` | `800482B0` | 60 | pl_mv05_w3 | Bio2/prog/PL_WEP2.C | n/a |
| `80048314` | `800482EC` | 1160 | pl_mv05_w3_t2 | Bio2/prog/PL_WEP2.C | n/a |
| `8004879C` | `80048774` | 60 | pl_mv05_w4 | Bio2/prog/PL_WEP2.C | n/a |
| `800487D8` | `800487B0` | 888 | pl_mv05_w4_t2 | Bio2/prog/PL_WEP2.C | n/a |
| `80048B50` | `80048B28` | 60 | pl_mv05_w5 | Bio2/prog/PL_WEP2.C | n/a |
| `80048B8C` | `80048B64` | 920 | pl_mv05_w5_t2 | Bio2/prog/PL_WEP2.C | n/a |
| `80048F24` | `80048EFC` | 216 | Poly_eff2_init | Bio2/prog/POLY_SUB.C | n/a |
| `80048FFC` | `80048FD4` | 932 | Move_poly_eff2 | Bio2/prog/POLY_SUB.C | n/a |
| `800493A0` | `80049378` | 676 | Sort_poly_eff2 | Bio2/prog/POLY_SUB.C | n/a |
| `80049644` | `8004961C` | 116 | Poly_eff_init | Bio2/prog/POLY_SUB.C | n/a |
| `800496B8` | `80049690` | 572 | Set_poly_eff | Bio2/prog/POLY_SUB.C | n/a |
| `800498F4` | `800498CC` | 424 | Sort_poly_eff | Bio2/prog/POLY_SUB.C | n/a |
| `80049A9C` | `80049A74` | 52 | Psp_init0 | Bio2/prog/PSP.C | n/a |
| `80049AD0` | `80049AA8` | 76 | Psp_init1 | Bio2/prog/PSP.C | n/a |
| `80049B1C` | `80049AF4` | 396 | Psp_set | Bio2/prog/PSP.C | n/a |
| `80049CA8` | `80049C80` | 328 | Psp_trans | Bio2/prog/PSP.C | n/a |
| `80049DF0` | `80049DC8` | 88 | Psp_ctr | Bio2/prog/PSP.C | n/a |
| `80049E48` | `80049E20` | 1400 | Set_room | Bio2/prog/ROOM.C | n/a |
| `8004A3C0` | `8004A398` | 84 | Set_stage | Bio2/prog/ROOM.C | n/a |
| `8004A414` | `8004A3EC` | 640 | Replace_rdt | Bio2/prog/ROOM.C | n/a |
| `8004A694` | `8004A66C` | 372 | Em_init_move | Bio2/prog/ROOM.C | n/a |
| `8004A808` | `8004A7E0` | 584 | Root_ck | Bio2/prog/ROOT_CK.C | n/a |
| `8004AA50` | `8004AA28` | 104 | Rnd_area | Bio2/prog/ROOT_CK.C | n/a |
| `8004AAB8` | `8004AA90` | 168 | Guide_check | Bio2/prog/ROOT_CK.C | n/a |
| `8004AB60` | `8004AB38` | 2136 | kara_rootck2 | Bio2/prog/ROOT_CK.C | n/a |
| `8004B3B8` | `8004B390` | 124 | Sa_dat_set | Bio2/prog/SABUN.C | n/a |
| `8004B434` | `8004B40C` | 768 | Sa_parts_mod | Bio2/prog/SABUN.C | n/a |
| `8004B734` | `8004B70C` | 956 | Sa_parts_allmv2 | Bio2/prog/SABUN.C | n/a |
| `8004BAF0` | `8004BAC8` | 824 | Sa_parts_allmv | Bio2/prog/SABUN.C | n/a |
| `8004BE28` | `8004BE00` | 360 | Sa_parts_offset_allmv | Bio2/prog/SABUN.C | n/a |
| `8004BF90` | `8004BF68` | 520 | Sa_morph_trans | Bio2/prog/SABUN.C | n/a |
| `8004C198` | `8004C170` | 36 | Sca_get_area | Bio2/prog/SCA.C | n/a |
| `8004C1BC` | `8004C194` | 1180 | Sca_ck_hit | Bio2/prog/SCA.C | n/a |
| `8004C658` | `8004C630` | 512 | Sca_ck_hit_om | Bio2/prog/SCA.C | n/a |
| `8004C858` | `8004C830` | 168 | Sca_hit_box2 | Bio2/prog/SCA.C | n/a |
| `8004C900` | `8004C8D8` | 360 | Sca_hit_box | Bio2/prog/SCA.C | n/a |
| `8004CA68` | `8004CA40` | 360 | Sca_hosei_box | Bio2/prog/SCA.C | n/a |
| `8004CBD0` | `8004CBA8` | 1016 | Sca_hit_naname_a | Bio2/prog/SCA.C | n/a |
| `8004CFC8` | `8004CFA0` | 128 | Sca_ck_naname_a | Bio2/prog/SCA.C | n/a |
| `8004D048` | `8004D020` | 1084 | Sca_hit_naname_b | Bio2/prog/SCA.C | n/a |
| `8004D484` | `8004D45C` | 132 | Sca_ck_naname_b | Bio2/prog/SCA.C | n/a |
| `8004D508` | `8004D4E0` | 1080 | Sca_hit_naname_c | Bio2/prog/SCA.C | n/a |
| `8004D940` | `8004D918` | 116 | Sca_ck_naname_c | Bio2/prog/SCA.C | n/a |
| `8004D9B4` | `8004D98C` | 1076 | Sca_hit_naname_d | Bio2/prog/SCA.C | n/a |
| `8004DDE8` | `8004DDC0` | 124 | Sca_ck_naname_d | Bio2/prog/SCA.C | n/a |
| `8004DE64` | `8004DE3C` | 2992 | Sca_hit_hishi | Bio2/prog/SCA.C | n/a |
| `8004EA14` | `8004E9EC` | 572 | Sca_ck_hishi | Bio2/prog/SCA.C | n/a |
| `8004EC50` | `8004EC28` | 308 | Sca_hit_circle | Bio2/prog/SCA.C | n/a |
| `8004ED84` | `8004ED5C` | 108 | Sca_ck_circle | Bio2/prog/SCA.C | n/a |
| `8004EDF0` | `8004EDC8` | 284 | Sca_hit_koban_x | Bio2/prog/SCA.C | n/a |
| `8004EF0C` | `8004EEE4` | 312 | Sca_ck_koban_x | Bio2/prog/SCA.C | n/a |
| `8004F044` | `8004F01C` | 312 | Sca_hit_koban_z | Bio2/prog/SCA.C | n/a |
| `8004F17C` | `8004F154` | 304 | Sca_ck_koban_z | Bio2/prog/SCA.C | n/a |
| `8004F2AC` | `8004F284` | 496 | Sca_hit_slope | Bio2/prog/SCA.C | n/a |
| `8004F49C` | `8004F474` | 604 | Sca_hit_stairs | Bio2/prog/SCA.C | n/a |
| `8004F6F8` | `8004F6D0` | 448 | Sca_hit_curve | Bio2/prog/SCA.C | n/a |
| `8004F8B8` | `8004F890` | 368 | Sca_get_slope_high | Bio2/prog/SCA.C | n/a |
| `8004FA28` | `8004FA00` | 272 | Sca_get_stairs_high | Bio2/prog/SCA.C | n/a |
| `8004FB38` | `8004FB10` | 104 | Sca_get_curve_high | Bio2/prog/SCA.C | n/a |
| `8004FBA0` | `8004FB78` | 1392 | Sca_get_ground | Bio2/prog/SCA.C | n/a |
| `80050110` | `800500E8` | 172 | Sca_get_dir | Bio2/prog/SCA.C | n/a |
| `800501BC` | `80050194` | 512 | Sca_get_dir_super | Bio2/prog/SCA.C | n/a |
| `800503BC` | `80050394` | 152 | Sca_get_dir_super_tmp | Bio2/prog/SCA.C | n/a |
| `80050454` | `8005042C` | 136 | Get_axis | Bio2/prog/SCA.C | n/a |
| `800504DC` | `800504B4` | 160 | Get_axis2 | Bio2/prog/SCA.C | n/a |
| `8005057C` | `80050554` | 128 | Sca_get_pos | Bio2/prog/SCA.C | n/a |
| `800505FC` | `800505D4` | 352 | Sca_get_pos_super | Bio2/prog/SCA.C | n/a |
| `8005075C` | `80050734` | 252 | Sca_get_pos_super_tmp | Bio2/prog/SCA.C | n/a |
| `80050858` | `80050830` | 1832 | Sca_ck_line | Bio2/prog/SCA.C | n/a |
| `80050F80` | `80050F58` | 72 | Sca_get_high | Bio2/prog/SCA.C | n/a |
| `80050FC8` | `80050FA0` | 44 | Sca_get_low | Bio2/prog/SCA.C | n/a |
| `80050FF4` | `80050FCC` | 148 | Sca_search | Bio2/prog/SCA.C | n/a |
| `80051088` | `80051060` | 1124 | Sce_at_check | Bio2/prog/SCE_AT.C | n/a |
| `800514EC` | `800514C4` | 40 | Nothing | Bio2/prog/SCE_AT.C | n/a |
| `80051514` | `800514EC` | 516 | Sce_Door | Bio2/prog/SCE_AT.C | n/a |
| `80051718` | `800516F0` | 364 | Key_lost | Bio2/prog/SCE_AT.C | n/a |
| `80051884` | `8005185C` | 188 | Sce_Item | Bio2/prog/SCE_AT.C | n/a |
| `80051940` | `80051918` | 8 | Sce_Normal | Bio2/prog/SCE_AT.C | n/a |
| `80051948` | `80051920` | 56 | Sce_Message | Bio2/prog/SCE_AT.C | n/a |
| `80051980` | `80051958` | 64 | Sce_Event | Bio2/prog/SCE_AT.C | n/a |
| `800519C0` | `80051998` | 108 | Sce_Flg_chg | Bio2/prog/SCE_AT.C | n/a |
| `80051A2C` | `80051A04` | 28 | Sce_Water | Bio2/prog/SCE_AT.C | n/a |
| `80051A48` | `80051A20` | 104 | Sce_Move | Bio2/prog/SCE_AT.C | n/a |
| `80051AB0` | `80051A88` | 84 | Sce_Save | Bio2/prog/SCE_AT.C | n/a |
| `80051B04` | `80051ADC` | 284 | Save_entrance | Bio2/prog/SCE_AT.C | n/a |
| `80051C20` | `80051BF8` | 68 | Sce_Itembox | Bio2/prog/SCE_AT.C | n/a |
| `80051C64` | `80051C3C` | 528 | Item_box_entrance | Bio2/prog/SCE_AT.C | n/a |
| `80051E74` | `80051E4C` | 400 | Sce_Damage | Bio2/prog/SCE_AT.C | n/a |
| `80052004` | `80051FDC` | 64 | Sce_Status | Bio2/prog/SCE_AT.C | n/a |
| `80052044` | `8005201C` | 648 | Sce_Hikidashi | Bio2/prog/SCE_AT.C | n/a |
| `800522CC` | `800522A4` | 852 | Hikidashi_entrance | Bio2/prog/SCE_AT.C | n/a |
| `80052620` | `800525F8` | 44 | Sce_Windows | Bio2/prog/SCE_AT.C | n/a |
| `8005264C` | `80052624` | 360 | Sce_at | Bio2/prog/SCE_AT.C | n/a |
| `800527B4` | `8005278C` | 308 | Water_ck | Bio2/prog/SCE_AT.C | n/a |
| `800528E8` | `800528C0` | 204 | Floor_check | Bio2/prog/SCE_AT.C | n/a |
| `800529B4` | `8005298C` | 72 | Sce_test_init | Bio2/prog/SCE0.C | n/a |
| `800529FC` | `800529D4` | 248 | Sce_rnd_item_set | Bio2/prog/SCE0.C | n/a |
| `80052AF4` | `80052ACC` | 68 | Em_kind_search | Bio2/prog/SCE0.C | n/a |
| `80052B38` | `80052B10` | 360 | Sce_se_set | Bio2/prog/SCE0.C | n/a |
| `80052CA0` | `80052C78` | 116 | Sce_rnd_set | Bio2/prog/SCE0.C | n/a |
| `80052D14` | `80052CEC` | 268 | Sce_model_init | Bio2/prog/SCE0.C | n/a |
| `80052E20` | `80052DF8` | 92 | Sce_work_clr | Bio2/prog/SCE0.C | n/a |
| `80052E7C` | `80052E54` | 192 | Sce_work_clr_at | Bio2/prog/SCE0.C | n/a |
| `80052F3C` | `80052F14` | 388 | Sce_work_clr_set | Bio2/prog/SCE0.C | n/a |
| `800530C0` | `80053098` | 44 | Sce_aot_init | Bio2/prog/SCE0.C | n/a |
| `800530EC` | `800530C4` | 76 | Event_init | Bio2/prog/SCE0.C | n/a |
| `80053138` | `80053110` | 268 | Event_exec | Bio2/prog/SCE0.C | n/a |
| `80053244` | `8005321C` | 148 | Sce_col_chg_init | Bio2/prog/SCE0.C | n/a |
| `800532D8` | `800532B0` | 188 | Sce_mirror_init | Bio2/prog/SCE0.C | n/a |
| `80053394` | `8005336C` | 220 | Sce_kirakira_set | Bio2/prog/SCE0.C | n/a |
| `80053470` | `80053448` | 84 | Sce_fade_chk | Bio2/prog/SCE0.C | n/a |
| `800534C4` | `8005349C` | 100 | Stage_room_to_mapno | Bio2/prog/SCE0.C | n/a |
| `80053528` | `80053500` | 284 | Sce_scheduler_set | Bio2/prog/SCE0.C | n/a |
| `80053644` | `8005361C` | 128 | Sce_scheduler | Bio2/prog/SCE0.C | n/a |
| `800536C4` | `8005369C` | 264 | Sce_scheduler_main | Bio2/prog/SCE0.C | n/a |
| `800537CC` | `800537A4` | 24 | Break_point | Bio2/prog/SCE1.C | n/a |
| `800537E4` | `800537BC` | 24 | Nop | Bio2/prog/SCE1.C | n/a |
| `800537FC` | `800537D4` | 100 | Evt_end | Bio2/prog/SCE1.C | n/a |
| `80053860` | `80053838` | 24 | Evt_next | Bio2/prog/SCE1.C | n/a |
| `80053878` | `80053850` | 44 | Evt_chain | Bio2/prog/SCE1.C | n/a |
| `800538A4` | `8005387C` | 56 | Evt_exec | Bio2/prog/SCE1.C | n/a |
| `800538DC` | `800538B4` | 72 | Evt_kill | Bio2/prog/SCE1.C | n/a |
| `80053924` | `800538FC` | 64 | Ifel_ck | Bio2/prog/SCE1.C | n/a |
| `80053964` | `8005393C` | 60 | Else_ck | Bio2/prog/SCE1.C | n/a |
| `800539A0` | `80053978` | 60 | Endif | Bio2/prog/SCE1.C | n/a |
| `800539DC` | `800539B4` | 72 | Sleep | Bio2/prog/SCE1.C | n/a |
| `80053A24` | `800539FC` | 104 | Sleeping | Bio2/prog/SCE1.C | n/a |
| `80053A8C` | `80053A64` | 52 | Wsleep | Bio2/prog/SCE1.C | n/a |
| `80053AC0` | `80053A98` | 92 | Wsleeping | Bio2/prog/SCE1.C | n/a |
| `80053B1C` | `80053AF4` | 184 | For | Bio2/prog/SCE1.C | n/a |
| `80053BD4` | `80053BAC` | 232 | For2 | Bio2/prog/SCE1.C | n/a |
| `80053CBC` | `80053C94` | 128 | Next | Bio2/prog/SCE1.C | n/a |
| `80053D3C` | `80053D14` | 208 | While | Bio2/prog/SCE1.C | n/a |
| `80053E0C` | `80053DE4` | 68 | Ewhile | Bio2/prog/SCE1.C | n/a |
| `80053E50` | `80053E28` | 116 | Do | Bio2/prog/SCE1.C | n/a |
| `80053EC4` | `80053E9C` | 140 | Edwhile | Bio2/prog/SCE1.C | n/a |
| `80053F50` | `80053F28` | 208 | While_main | Bio2/prog/SCE1.C | n/a |
| `80054020` | `80053FF8` | 216 | Switch | Bio2/prog/SCE1.C | n/a |
| `800540F8` | `800540D0` | 24 | Case | Bio2/prog/SCE1.C | n/a |
| `80054110` | `800540E8` | 24 | Default | Bio2/prog/SCE1.C | n/a |
| `80054128` | `80054100` | 52 | Eswitch | Bio2/prog/SCE1.C | n/a |
| `8005415C` | `80054134` | 76 | Goto | Bio2/prog/SCE1.C | n/a |
| `800541A8` | `80054180` | 104 | Gosub | Bio2/prog/SCE1.C | n/a |
| `80054210` | `800541E8` | 88 | Return | Bio2/prog/SCE1.C | n/a |
| `80054268` | `80054240` | 76 | Break | Bio2/prog/SCE1.C | n/a |
| `800542B4` | `8005428C` | 92 | Work_copy | Bio2/prog/SCE1.C | n/a |
| `80054310` | `800542E8` | 68 | Rbj_reset | Bio2/prog/SCE1.C | n/a |
| `80054354` | `8005432C` | 96 | Ck | Bio2/prog/SCE1.C | n/a |
| `800543B4` | `8005438C` | 192 | Set | Bio2/prog/SCE1.C | n/a |
| `80054474` | `8005444C` | 168 | Cmp | Bio2/prog/SCE1.C | n/a |
| `8005451C` | `800544F4` | 48 | Save | Bio2/prog/SCE1.C | n/a |
| `8005454C` | `80054524` | 64 | Copy | Bio2/prog/SCE1.C | n/a |
| `8005458C` | `80054564` | 76 | Calc | Bio2/prog/SCE1.C | n/a |
| `800545D8` | `800545B0` | 92 | Calc2 | Bio2/prog/SCE1.C | n/a |
| `80054634` | `8005460C` | 300 | Calc_branch | Bio2/prog/SCE1.C | n/a |
| `80054760` | `80054738` | 44 | Sce_rnd | Bio2/prog/SCE1.C | n/a |
| `8005478C` | `80054764` | 144 | Cut_chg | Bio2/prog/SCE1.C | n/a |
| `8005481C` | `800547F4` | 104 | Cut_old | Bio2/prog/SCE1.C | n/a |
| `80054884` | `8005485C` | 68 | Cut_chg_main | Bio2/prog/SCE1.C | n/a |
| `800548C8` | `800548A0` | 104 | Cut_auto | Bio2/prog/SCE1.C | n/a |
| `80054930` | `80054908` | 228 | Cut_replace | Bio2/prog/SCE1.C | n/a |
| `80054A14` | `800549EC` | 120 | Cut_be_set | Bio2/prog/SCE1.C | n/a |
| `80054A8C` | `80054A64` | 104 | Message_on | Bio2/prog/SCE1.C | n/a |
| `80054AF4` | `80054ACC` | 108 | Aot_set | Bio2/prog/SCE1.C | n/a |
| `80054B60` | `80054B38` | 132 | Aot_set_4p | Bio2/prog/SCE1.C | n/a |
| `80054BE4` | `80054BBC` | 108 | Door_aot_set | Bio2/prog/SCE1.C | n/a |
| `80054C50` | `80054C28` | 132 | Door_aot_set_4p | Bio2/prog/SCE1.C | n/a |
| `80054CD4` | `80054CAC` | 320 | Item_aot_set | Bio2/prog/SCE1.C | n/a |
| `80054E14` | `80054DEC` | 500 | Item_aot_set2 | Bio2/prog/SCE1.C | n/a |
| `80055008` | `80054FE0` | 332 | Item_aot_set_4p | Bio2/prog/SCE1.C | n/a |
| `80055154` | `8005512C` | 116 | Aot_reset | Bio2/prog/SCE1.C | n/a |
| `800551C8` | `800551A0` | 152 | Aot_on | Bio2/prog/SCE1.C | n/a |
| `80055260` | `80055238` | 684 | Obj_model_set | Bio2/prog/SCE1.C | n/a |
| `8005550C` | `800554E4` | 372 | Super_set | Bio2/prog/SCE1.C | n/a |
| `80055680` | `80055658` | 560 | Super_on | Bio2/prog/SCE1.C | n/a |
| `800558B0` | `80055888` | 84 | Super_reset | Bio2/prog/SCE1.C | n/a |
| `80055904` | `800558DC` | 204 | Work_set | Bio2/prog/SCE1.C | n/a |
| `800559D0` | `800559A8` | 180 | Parts_set | Bio2/prog/SCE1.C | n/a |
| `80055A84` | `80055A5C` | 44 | Speed_set | Bio2/prog/SCE1.C | n/a |
| `80055AB0` | `80055A88` | 124 | Add_speed | Bio2/prog/SCE1.C | n/a |
| `80055B2C` | `80055B04` | 116 | Add_aspeed | Bio2/prog/SCE1.C | n/a |
| `80055BA0` | `80055B78` | 48 | Pos_set | Bio2/prog/SCE1.C | n/a |
| `80055BD0` | `80055BA8` | 48 | Dir_set | Bio2/prog/SCE1.C | n/a |
| `80055C00` | `80055BD8` | 80 | Member_set | Bio2/prog/SCE1.C | n/a |
| `80055C50` | `80055C28` | 96 | Member_set2 | Bio2/prog/SCE1.C | n/a |
| `80055CB0` | `80055C88` | 392 | Member_set_branch | Bio2/prog/SCE1.C | n/a |
| `80055E38` | `80055E10` | 84 | Member_copy | Bio2/prog/SCE1.C | n/a |
| `80055E8C` | `80055E64` | 196 | Member_cmp | Bio2/prog/SCE1.C | n/a |
| `80055F50` | `80055F28` | 568 | Load_member_branch | Bio2/prog/SCE1.C | n/a |
| `80056188` | `80056160` | 108 | Member_calc | Bio2/prog/SCE1.C | n/a |
| `800561F4` | `800561CC` | 112 | Member_calc2 | Bio2/prog/SCE1.C | n/a |
| `80056264` | `8005623C` | 388 | Load_member_addr_branch | Bio2/prog/SCE1.C | n/a |
| `800563E8` | `800563C0` | 64 | Dir_ck | Bio2/prog/SCE1.C | n/a |
| `80056428` | `80056400` | 308 | Se_on | Bio2/prog/SCE2.C | n/a |
| `8005655C` | `80056534` | 72 | Sca_id_set | Bio2/prog/SCE2.C | n/a |
| `800565A4` | `8005657C` | 160 | Sce_espr_on | Bio2/prog/SCE2.C | n/a |
| `80056644` | `8005661C` | 172 | Sce_espr_on2 | Bio2/prog/SCE2.C | n/a |
| `800566F0` | `800566C8` | 196 | Sce_espr3d_on | Bio2/prog/SCE2.C | n/a |
| `800567B4` | `8005678C` | 208 | Sce_espr3d_on2 | Bio2/prog/SCE2.C | n/a |
| `80056884` | `8005685C` | 100 | Sce_espr_kill | Bio2/prog/SCE2.C | n/a |
| `800568E8` | `800568C0` | 72 | Sce_espr_kill2 | Bio2/prog/SCE2.C | n/a |
| `80056930` | `80056908` | 164 | Sce_espr_task | Bio2/prog/SCE2.C | n/a |
| `800569D4` | `800569AC` | 100 | Sce_espr_control | Bio2/prog/SCE2.C | n/a |
| `80056A38` | `80056A10` | 340 | Get_matrix | Bio2/prog/SCE2.C | n/a |
| `80056B8C` | `80056B64` | 76 | Plc_motion | Bio2/prog/SCE2.C | n/a |
| `80056BD8` | `80056BB0` | 488 | Plc_dest | Bio2/prog/SCE2.C | n/a |
| `80056DC0` | `80056D98` | 56 | Plc_gun | Bio2/prog/SCE2.C | n/a |
| `80056DF8` | `80056DD0` | 100 | Plc_gun_eff | Bio2/prog/SCE2.C | n/a |
| `80056E5C` | `80056E34` | 320 | Plc_neck | Bio2/prog/SCE2.C | n/a |
| `80056F9C` | `80056F74` | 84 | Plc_ret | Bio2/prog/SCE2.C | n/a |
| `80056FF0` | `80056FC8` | 72 | Plc_stop | Bio2/prog/SCE2.C | n/a |
| `80057038` | `80057010` | 132 | Plc_flg | Bio2/prog/SCE2.C | n/a |
| `800570BC` | `80057094` | 100 | Plc_rot | Bio2/prog/SCE2.C | n/a |
| `80057120` | `800570F8` | 44 | Plc_cnt | Bio2/prog/SCE2.C | n/a |
| `8005714C` | `80057124` | 1480 | Sce_em_set | Bio2/prog/SCE2.C | n/a |
| `80057714` | `800576EC` | 1684 | Sce_em_set2 | Bio2/prog/SCE2.C | n/a |
| `80057DA8` | `80057D80` | 60 | Sce_key_ck | Bio2/prog/SCE2.C | n/a |
| `80057DE4` | `80057DBC` | 60 | Sce_trg_ck | Bio2/prog/SCE2.C | n/a |
| `80057E20` | `80057DF8` | 120 | Sce_bgm_control | Bio2/prog/SCE2.C | n/a |
| `80057E98` | `80057E70` | 88 | Sce_bgmtbl_set | Bio2/prog/SCE2.C | n/a |
| `80057EF0` | `80057EC8` | 232 | Sce_fade_set | Bio2/prog/SCE2.C | n/a |
| `80057FD8` | `80057FB0` | 80 | Sce_fade_adjust | Bio2/prog/SCE2.C | n/a |
| `80058028` | `80058000` | 104 | Xa_on | Bio2/prog/SCE2.C | n/a |
| `80058090` | `80058068` | 60 | Xa_vol | Bio2/prog/SCE2.C | n/a |
| `800580CC` | `800580A4` | 152 | Se_vol | Bio2/prog/SCE2.C | n/a |
| `80058164` | `8005813C` | 176 | Sce_shake_on | Bio2/prog/SCE2.C | n/a |
| `80058214` | `800581EC` | 76 | Sce_line_start | Bio2/prog/SCE2.C | n/a |
| `80058260` | `80058238` | 88 | Sce_line_main | Bio2/prog/SCE2.C | n/a |
| `800582B8` | `80058290` | 56 | Sce_line_end | Bio2/prog/SCE2.C | n/a |
| `800582F0` | `800582C8` | 512 | Mizu_div_set | Bio2/prog/SCE2.C | n/a |
| `800584F0` | `800584C8` | 56 | Keep_Item_ck | Bio2/prog/SCE2.C | n/a |
| `80058528` | `80058500` | 188 | Sce_Item_cmp | Bio2/prog/SCE2.C | n/a |
| `800585E4` | `800585BC` | 124 | Sce_Item_lost | Bio2/prog/SCE2.C | n/a |
| `80058660` | `80058638` | 164 | Sce_Item_lost2 | Bio2/prog/SCE2.C | n/a |
| `80058704` | `800586DC` | 180 | Weapon_chg | Bio2/prog/SCE2.C | n/a |
| `800587B8` | `80058790` | 224 | Sce_Item_get | Bio2/prog/SCE2.C | n/a |
| `80058898` | `80058870` | 316 | Kage_set | Bio2/prog/SCE2.C | n/a |
| `800589D4` | `800589AC` | 184 | Light_pos_set | Bio2/prog/SCE2.C | n/a |
| `80058A8C` | `80058A64` | 76 | Light_kido_set | Bio2/prog/SCE2.C | n/a |
| `80058AD8` | `80058AB0` | 104 | Light_color_set | Bio2/prog/SCE2.C | n/a |
| `80058B40` | `80058B18` | 188 | Light_pos_set2 | Bio2/prog/SCE2.C | n/a |
| `80058BFC` | `80058BD4` | 80 | Light_kido_set2 | Bio2/prog/SCE2.C | n/a |
| `80058C4C` | `80058C24` | 108 | Light_color_set2 | Bio2/prog/SCE2.C | n/a |
| `80058CB8` | `80058C90` | 44 | Sce_scr_move | Bio2/prog/SCE2.C | n/a |
| `80058CE4` | `80058CBC` | 128 | Flr_set | Bio2/prog/SCE2.C | n/a |
| `80058D64` | `80058D3C` | 72 | Movie_on | Bio2/prog/SCE2.C | n/a |
| `80058DAC` | `80058D84` | 156 | Splc_ret | Bio2/prog/SCE2.C | n/a |
| `80058E48` | `80058E20` | 104 | Splc_sce | Bio2/prog/SCE2.C | n/a |
| `80058EB0` | `80058E88` | 72 | Evt_next2 | Bio2/prog/SCE2.C | n/a |
| `80058EF8` | `80058ED0` | 128 | Mirror_set | Bio2/prog/SCE2.C | n/a |
| `80058F78` | `80058F50` | 184 | Sce_parts_bomb | Bio2/prog/SCE2.C | n/a |
| `80059030` | `80059008` | 176 | Sce_parts_down | Bio2/prog/SCE2.C | n/a |
| `800590E0` | `800590B8` | 172 | Col_chg_set | Bio2/prog/SCE2.C | n/a |
| `8005918C` | `80059164` | 56 | Plc_heal | Bio2/prog/SCE2.C | n/a |
| `800591C4` | `8005919C` | 104 | St_map_hint | Bio2/prog/SCE2.C | n/a |
| `8005922C` | `80059204` | 204 | Sce_em_pos_ck | Bio2/prog/SCE2.C | n/a |
| `800592F8` | `800592D0` | 32 | Poison_ck | Bio2/prog/SCE2.C | n/a |
| `80059318` | `800592F0` | 48 | Poison_clr | Bio2/prog/SCE2.C | n/a |
| `80059348` | `80059320` | 76 | Vib_set0 | Bio2/prog/SCE2.C | n/a |
| `80059394` | `8005936C` | 80 | Vib_set1 | Bio2/prog/SCE2.C | n/a |
| `800593E4` | `800593BC` | 84 | Vib_fade_set | Bio2/prog/SCE2.C | n/a |
| `80059438` | `80059410` | 144 | Snd_sys_init | Bio2/prog/SND.C | n/a |
| `800594C8` | `800594A0` | 76 | Snd_vab_close | Bio2/prog/SND.C | n/a |
| `80059514` | `800594EC` | 288 | Snd_sys_init2 | Bio2/prog/SND.C | n/a |
| `80059634` | `8005960C` | 32 | Snd_sys_Allvoff | Bio2/prog/SND.C | n/a |
| `80059654` | `8005962C` | 336 | Snd_sys_init_sub | Bio2/prog/SND.C | n/a |
| `800597A4` | `8005977C` | 260 | Snd_key_off_all | Bio2/prog/SND.C | n/a |
| `800598A8` | `80059880` | 100 | Snd_sys_init_sub2 | Bio2/prog/SND.C | n/a |
| `8005990C` | `800598E4` | 128 | Snd_sys_start | Bio2/prog/SND.C | n/a |
| `8005998C` | `80059964` | 116 | Snd_sys_stereo | Bio2/prog/SND.C | n/a |
| `80059A00` | `800599D8` | 628 | Snd_sys_core_set | Bio2/prog/SND.C | n/a |
| `80059C74` | `80059C4C` | 480 | Snd_sys_arms_set | Bio2/prog/SND.C | n/a |
| `80059E54` | `80059E2C` | 584 | Snd_sys_room_set | Bio2/prog/SND.C | n/a |
| `8005A09C` | `8005A074` | 668 | Snd_sys_enem_set | Bio2/prog/SND.C | n/a |
| `8005A338` | `8005A310` | 220 | Snd_sys_pset | Bio2/prog/SND.C | n/a |
| `8005A414` | `8005A3EC` | 48 | Snd_bgm_data | Bio2/prog/SND.C | n/a |
| `8005A444` | `8005A41C` | 720 | Snd_bgm_set | Bio2/prog/SND.C | n/a |
| `8005A714` | `8005A6EC` | 372 | Snd_bgm_ck | Bio2/prog/SND.C | n/a |
| `8005A888` | `8005A860` | 244 | Snd_bgm_play_ck | Bio2/prog/SND.C | n/a |
| `8005A97C` | `8005A954` | 1236 | Snd_bgm_main | Bio2/prog/SND.C | n/a |
| `8005AE50` | `8005AE28` | 1172 | Snd_bgm_sub | Bio2/prog/SND.C | n/a |
| `8005B2E4` | `8005B2BC` | 1036 | Snd_bgm_fade_ON | Bio2/prog/SND.C | n/a |
| `8005B6F0` | `8005B6C8` | 772 | Snd_bgm_ctr | Bio2/prog/SND.C | n/a |
| `8005B9F4` | `8005B9CC` | 52 | Snd_bgm_tbl_set | Bio2/prog/SND.C | n/a |
| `8005BA28` | `8005BA00` | 836 | Snd_se_stad | Bio2/prog/SND.C | n/a |
| `8005BD6C` | `8005BD44` | 724 | Snd_se_enem | Bio2/prog/SND.C | n/a |
| `8005C040` | `8005C018` | 1444 | Snd_se_walk | Bio2/prog/SND.C | n/a |
| `8005C5E4` | `8005C5BC` | 840 | Snd_se_call | Bio2/prog/SND.C | n/a |
| `8005C92C` | `8005C904` | 68 | Snd_se_pri_ck | Bio2/prog/SND.C | n/a |
| `8005C970` | `8005C948` | 1076 | Snd_se_3D | Bio2/prog/SND.C | n/a |
| `8005CDA4` | `8005CD7C` | 140 | Snd_se_dir_ck | Bio2/prog/SND.C | n/a |
| `8005CE30` | `8005CE08` | 320 | Snd_bgm_pause | Bio2/prog/SND.C | n/a |
| `8005CF70` | `8005CF48` | 88 | Snd_cd_watchdog | Bio2/prog/SND.C | n/a |
| `8005CFC8` | `8005CFA0` | 5204 | Spl | Bio2/prog/SPL.C | n/a |
| `8005E41C` | `8005E3F4` | 8024 | Spl_set | Bio2/prog/SPL.C | n/a |
| `80060374` | `8006034C` | 568 | Spl_Root_ck_sys | Bio2/prog/SPL_AUTO.C | n/a |
| `800605AC` | `80060584` | 156 | Spl_Auto | Bio2/prog/SPL_AUTO.C | n/a |
| `80060648` | `80060620` | 10320 | Aida | Bio2/prog/SPL_AUTO.C | n/a |
| `80062E98` | `80062E70` | 724 | Aida_mv07 | Bio2/prog/SPL_AUTO.C | n/a |
| `8006316C` | `80063144` | 952 | Aida_mv08 | Bio2/prog/SPL_AUTO.C | n/a |
| `80063524` | `800634FC` | 6788 | Aida_mv09 | Bio2/prog/SPL_AUTO.C | n/a |
| `80064FA8` | `80064F80` | 256 | Spl_dm00 | Bio2/prog/SPL_AUTO.C | n/a |
| `800650A8` | `80065080` | 328 | Spl_dm01 | Bio2/prog/SPL_AUTO.C | n/a |
| `800651F0` | `800651C8` | 268 | Spl_die00 | Bio2/prog/SPL_AUTO.C | n/a |
| `800652FC` | `800652D4` | 32 | Aida_before | Bio2/prog/SPL_AUTO.C | n/a |
| `8006531C` | `800652F4` | 8 | Aida_after | Bio2/prog/SPL_AUTO.C | n/a |
| `80065324` | `800652FC` | 500 | Spl_soba_pos_set | Bio2/prog/SPL_AUTO.C | n/a |
| `80065518` | `800654F0` | 888 | Spl_enemy_ck | Bio2/prog/SPL_AUTO.C | n/a |
| `80065890` | `80065868` | 380 | Spl_em_pos_ck | Bio2/prog/SPL_AUTO.C | n/a |
| `80065A0C` | `800659E4` | 268 | Spl_em_cdir_ck | Bio2/prog/SPL_AUTO.C | n/a |
| `80065B18` | `80065AF0` | 132 | Spl_pllock_get | Bio2/prog/SPL_AUTO.C | n/a |
| `80065B9C` | `80065B74` | 236 | Spl_life_down | Bio2/prog/SPL_AUTO.C | n/a |
| `80065C88` | `80065C60` | 4988 | Spl_Scenario | Bio2/prog/SPL_SCE.C | n/a |
| `80067004` | `80066FDC` | 4196 | Spl_Sp_Move | Bio2/prog/SPL_SP.C | n/a |
| `80068068` | `80068040` | 1052 | Status_init | Bio2/prog/STATUS.C | n/a |
| `80068484` | `8006845C` | 1336 (disc 2: 1404) | Status_init_m | Bio2/prog/STATUS.C | n/a |
| `800689BC` | `800689D8` | 792 (disc 2: 764) | Status | Bio2/prog/STATUS.C | n/a |
| `80068CD4` | `80068CD4` | 564 | St_exit | Bio2/prog/STATUS.C | n/a |
| `80068F08` | `80068F08` | 56 | St_fade_out_set | Bio2/prog/STATUS.C | n/a |
| `80068F40` | `80068F40` | 92 | St_fade_out_wait | Bio2/prog/STATUS.C | n/a |
| `80068F9C` | `80068F9C` | 628 | St_chenge_pl | Bio2/prog/STATUS.C | n/a |
| `80069210` | `80069210` | 204 | pl_tim_load | Bio2/prog/STATUS.C | n/a |
| `800692DC` | `800692DC` | 64 | St_file_set | Bio2/prog/STATUS.C | n/a |
| `8006931C` | `8006931C` | 180 | St_room_set | Bio2/prog/STATUS.C | n/a |
| `800693D0` | `800693D0` | 172 | St_disp_name | Bio2/prog/STATUS.C | n/a |
| `8006947C` | `8006947C` | 60 | Set_iwork | Bio2/prog/STATUS.C | n/a |
| `800694B8` | `800694B8` | 128 | Set_iwork_num | Bio2/prog/STATUS.C | n/a |
| `80069538` | `80069538` | 88 | Check_pl_life | Bio2/prog/STATUS.C | n/a |
| `80069590` | `80069590` | 32 | Check_item_space | Bio2/prog/STATUS.C | n/a |
| `800695B0` | `800695B0` | 184 | Check_item_mix | Bio2/prog/STATUS.C | n/a |
| `80069668` | `80069668` | 100 | Search_item | Bio2/prog/STATUS.C | n/a |
| `800696CC` | `800696CC` | 72 | Search_item_id | Bio2/prog/STATUS.C | n/a |
| `80069714` | `80069714` | 416 | Sort_item | Bio2/prog/STATUS.C | n/a |
| `800698B4` | `800698B4` | 552 | Shift_item | Bio2/prog/STATUS.C | n/a |
| `80069ADC` | `80069ADC` | 216 | Set_item | Bio2/prog/STATUS.C | n/a |
| `80069BB4` | `80069BB4` | 140 | Pix_trans | Bio2/prog/STATUS.C | n/a |
| `80069C40` | `80069C40` | 328 | Pix_trans_pl | Bio2/prog/STATUS.C | n/a |
| `80069D88` | `80069D88` | 204 | Pix_move | Bio2/prog/STATUS.C | n/a |
| `80069E54` | `80069E54` | 152 | Pix_clear | Bio2/prog/STATUS.C | n/a |
| `80069EEC` | `80069EEC` | 104 | St_pltex_operation | Bio2/prog/STATUS.C | n/a |
| `80069F54` | `80069F54` | 376 | Tama_ck_i | Bio2/prog/STATUS.C | n/a |
| `8006A0CC` | `8006A0CC` | 368 | Tama_decrease_i | Bio2/prog/STATUS.C | n/a |
| `8006A23C` | `8006A23C` | 120 | Tama_reload_ck | Bio2/prog/STATUS.C | n/a |
| `8006A2B4` | `8006A2B4` | 216 | Tama_reload | Bio2/prog/STATUS.C | n/a |
| `8006A38C` | `8006A38C` | 488 | Check_cursol_distance | Bio2/prog/STATUS.C | n/a |
| `8006A574` | `8006A574` | 512 (disc 2: 440) | St_init00 | Bio2/prog/ST_SUB00.C | n/a |
| `8006A774` | `8006A72C` | 124 | St_main00 | Bio2/prog/ST_SUB00.C | n/a |
| `8006A7F0` | `8006A7A8` | 420 | St_menu0_select | Bio2/prog/ST_SUB00.C | n/a |
| `8006A994` | `8006A94C` | 1640 | St_menu0_item | Bio2/prog/ST_SUB00.C | n/a |
| `8006AFFC` | `8006AFB4` | 860 | St_com_use_equip | Bio2/prog/ST_SUB00.C | n/a |
| `8006B358` | `8006B310` | 3928 | St_com_mix | Bio2/prog/ST_SUB00.C | n/a |
| `8006C2B0` | `8006C268` | 1076 | St_com_inspect | Bio2/prog/ST_SUB00.C | n/a |
| `8006C6E4` | `8006C69C` | 3424 | St_menu0_file | Bio2/prog/ST_SUB00.C | n/a |
| `8006D444` | `8006D3FC` | 268 | file_moji_load | Bio2/prog/ST_SUB00.C | n/a |
| `8006D550` | `8006D508` | 256 | move_file_tag | Bio2/prog/ST_SUB00.C | n/a |
| `8006D650` | `8006D608` | 1268 | St_menu0_map | Bio2/prog/ST_SUB00.C | n/a |
| `8006DB44` | `8006DAFC` | 380 | St_init_map_floor | Bio2/prog/ST_SUB00.C | n/a |
| `8006DCC0` | `8006DC78` | 480 | St_disp_map_floor | Bio2/prog/ST_SUB00.C | n/a |
| `8006DEA0` | `8006DE58` | 640 | St_init_disp_map | Bio2/prog/ST_SUB00.C | n/a |
| `8006E120` | `8006E0D8` | 1744 | St_disp_map | Bio2/prog/ST_SUB00.C | n/a |
| `8006E7F0` | `8006E7A8` | 760 | Check_map_no | Bio2/prog/ST_SUB00.C | n/a |
| `8006EAE8` | `8006EAA0` | 464 | Check_room_no | Bio2/prog/ST_SUB00.C | n/a |
| `8006ECB8` | `8006EC70` | 800 | St_menu1_map | Bio2/prog/ST_SUB00.C | n/a |
| `8006EFD8` | `8006EF90` | 396 | St_init03 | Bio2/prog/ST_SUB00.C | n/a |
| `8006F164` | `8006F11C` | 96 | St_main03 | Bio2/prog/ST_SUB00.C | n/a |
| `8006F1C4` | `8006F17C` | 1252 | St_disp_map_rooms | Bio2/prog/ST_SUB00.C | n/a |
| `8006F6A8` | `8006F660` | 464 | St_init_map_rooms | Bio2/prog/ST_SUB00.C | n/a |
| `8006F878` | `8006F830` | 60 | St_map_cancel | Bio2/prog/ST_SUB00.C | n/a |
| `8006F8B4` | `8006F86C` | 76 | St_main_map_rooms | Bio2/prog/ST_SUB00.C | n/a |
| `8006F900` | `8006F8B8` | 612 | St_init01 | Bio2/prog/ST_SUB01.C | n/a |
| `8006FB64` | `8006FB1C` | 112 | St_main01 | Bio2/prog/ST_SUB01.C | n/a |
| `8006FBD4` | `8006FB8C` | 132 | St_select_menu_m | Bio2/prog/ST_SUB01.C | n/a |
| `8006FC58` | `8006FC10` | 1888 | St_select_item_m | Bio2/prog/ST_SUB01.C | n/a |
| `800703B8` | `80070370` | 2720 | Exchange_item | Bio2/prog/ST_SUB01.C | n/a |
| `80070E58` | `80070E10` | 644 | St_init_itembox | Bio2/prog/ST_SUB01.C | n/a |
| `800710DC` | `80071094` | 2756 | St_disp_itembox | Bio2/prog/ST_SUB01.C | n/a |
| `80071BA0` | `80071B58` | 628 | St_init02 | Bio2/prog/ST_SUB02.C | n/a |
| `80071E14` | `80071DCC` | 160 | St_main02 | Bio2/prog/ST_SUB02.C | n/a |
| `80071EB4` | `80071E6C` | 412 | St_get_check | Bio2/prog/ST_SUB02.C | n/a |
| `80072050` | `80072008` | 1124 | St_get_item | Bio2/prog/ST_SUB02.C | n/a |
| `800724B4` | `8007246C` | 664 | St_disp_file2 | Bio2/prog/ST_SUB02.C | n/a |
| `8007274C` | `80072704` | 1232 | St_get_file | Bio2/prog/ST_SUB02.C | n/a |
| `80072C1C` | `80072BD4` | 80 | St_init_disp_num | Bio2/prog/ST_SUB04.C | n/a |
| `80072C6C` | `80072C24` | 928 | St_disp_num | Bio2/prog/ST_SUB04.C | n/a |
| `8007300C` | `80072FC4` | 580 | print_num | Bio2/prog/ST_SUB04.C | n/a |
| `80073250` | `80073208` | 256 | St_init_disp_cursol0 | Bio2/prog/ST_SUB04.C | n/a |
| `80073350` | `80073308` | 552 | St_disp_cursol0 | Bio2/prog/ST_SUB04.C | n/a |
| `80073578` | `80073530` | 252 | St_init_disp_cursol1 | Bio2/prog/ST_SUB04.C | n/a |
| `80073674` | `8007362C` | 524 | St_disp_cursol1 | Bio2/prog/ST_SUB04.C | n/a |
| `80073880` | `80073838` | 560 | St_init_disp_face | Bio2/prog/ST_SUB04.C | n/a |
| `80073AB0` | `80073A68` | 752 | St_disp_face | Bio2/prog/ST_SUB04.C | n/a |
| `80073DA0` | `80073D58` | 304 | St_init_disp_message | Bio2/prog/ST_SUB04.C | n/a |
| `80073ED0` | `80073E88` | 324 | St_disp_message | Bio2/prog/ST_SUB04.C | n/a |
| `80074014` | `80073FCC` | 332 | St_init_disp_frame | Bio2/prog/ST_SUB04.C | n/a |
| `80074160` | `80074118` | 416 | St_disp_frame | Bio2/prog/ST_SUB04.C | n/a |
| `80074300` | `800742B8` | 248 | St_init_disp_menu0 | Bio2/prog/ST_SUB04.C | n/a |
| `800743F8` | `800743B0` | 536 | St_disp_menu0 | Bio2/prog/ST_SUB04.C | n/a |
| `80074610` | `800745C8` | 632 | St_init_disp_menu1 | Bio2/prog/ST_SUB04.C | n/a |
| `80074888` | `80074840` | 524 | St_disp_menu1 | Bio2/prog/ST_SUB04.C | n/a |
| `80074A94` | `80074A4C` | 284 | St_init_disp_itemlist | Bio2/prog/ST_SUB04.C | n/a |
| `80074BB0` | `80074B68` | 720 | St_disp_itemlist | Bio2/prog/ST_SUB04.C | n/a |
| `80074E80` | `80074E38` | 204 | St_init_disp_equip | Bio2/prog/ST_SUB04.C | n/a |
| `80074F4C` | `80074F04` | 672 | St_disp_equip | Bio2/prog/ST_SUB04.C | n/a |
| `800751EC` | `800751A4` | 128 | St_init_disp_wall | Bio2/prog/ST_SUB04.C | n/a |
| `8007526C` | `80075224` | 244 | St_disp_wall | Bio2/prog/ST_SUB04.C | n/a |
| `80075360` | `80075318` | 332 | St_init_disp_ECG | Bio2/prog/ST_SUB04.C | n/a |
| `800754AC` | `80075464` | 1364 | St_disp_ECG | Bio2/prog/ST_SUB04.C | n/a |
| `80075A00` | `800759B8` | 552 | St_init_disp_itp | Bio2/prog/ST_SUB04.C | n/a |
| `80075C28` | `80075BE0` | 412 | St_disp_itp | Bio2/prog/ST_SUB04.C | n/a |
| `80075DC4` | `80075D7C` | 212 | St_init_disp_filesel | Bio2/prog/ST_SUB04.C | n/a |
| `80075E98` | `80075E50` | 312 | St_disp_filesel | Bio2/prog/ST_SUB04.C | n/a |
| `80075FD0` | `80075F88` | 488 | St_init_disp_file | Bio2/prog/ST_SUB04.C | n/a |
| `800761B8` | `80076170` | 736 | St_disp_file | Bio2/prog/ST_SUB04.C | n/a |
| `80076498` | `80076450` | 424 | ST_Om_trans | Bio2/prog/ST_SUB04.C | n/a |
| `80076640` | `800765F8` | 900 | model_disp | Bio2/prog/ST_SUB04.C | n/a |
| `800769C4` | `8007697C` | 60 | Vram_clr | Bio2/prog/SUB.C | n/a |
| `80076A00` | `800769B8` | 40 | Memcpy | Bio2/prog/SUB.C | n/a |
| `80076A28` | `800769E0` | 24 | Memclr | Bio2/prog/SUB.C | n/a |
| `80076A40` | `800769F8` | 288 | Mapping_tim | Bio2/prog/SUB.C | n/a |
| `80076B60` | `80076B18` | 336 | Mapping_tmd | Bio2/prog/SUB.C | n/a |
| `80076CB0` | `80076C68` | 728 | Set_view | Bio2/prog/SUB.C | n/a |
| `80076F88` | `80076F40` | 632 | Set_light | Bio2/prog/SUB.C | n/a |
| `80077200` | `800771B8` | 268 | Set_Light_data | Bio2/prog/SUB.C | n/a |
| `8007730C` | `800772C4` | 40 | Flg_on | Bio2/prog/SUB.C | n/a |
| `80077334` | `800772EC` | 44 | Flg_off | Bio2/prog/SUB.C | n/a |
| `80077360` | `80077318` | 36 | Flg_ck | Bio2/prog/SUB.C | n/a |
| `80077384` | `8007733C` | 104 | Rot_vector | Bio2/prog/SUB.C | n/a |
| `800773EC` | `800773A4` | 128 | Rot_vector_super | Bio2/prog/SUB.C | n/a |
| `8007746C` | `80077424` | 404 | Rot_add_matrix | Bio2/prog/SUB.C | n/a |
| `80077600` | `800775B8` | 156 | Set_front_pos | Bio2/prog/SUB.C | n/a |
| `8007769C` | `80077654` | 60 | SetSpadStack | Bio2/prog/SUB.C | n/a |
| `800776D8` | `80077690` | 48 | ResetSpadStack | Bio2/prog/SUB.C | n/a |
| `80077708` | `800776C0` | 68 | SetSpadStack2 | Bio2/prog/SUB.C | n/a |
| `8007774C` | `80077704` | 48 | ResetSpadStack2 | Bio2/prog/SUB.C | n/a |
| `8007777C` | `80077734` | 120 | Get_work | Bio2/prog/SUB.C | n/a |
| `800777F4` | `800777AC` | 128 | Free_work | Bio2/prog/SUB.C | n/a |
| `80077874` | `8007782C` | 132 | Prim_trans | Bio2/prog/TRANS.C | n/a |
| `800778F8` | `800778B0` | 44 | Trans_pointer_set | Bio2/prog/TRANS.C | n/a |
| `80077924` | `800778DC` | 1452 | Eff_sprt_trans | Bio2/prog/TRANS.C | n/a |
| `80077ED0` | `80077E88` | 676 | Esp_trans_main | Bio2/prog/TRANS.C | n/a |
| `80078174` | `8007812C` | 576 | Esp_trans_3d | Bio2/prog/TRANS.C | n/a |
| `800783B4` | `8007836C` | 76 | Trans_work_init | Bio2/prog/TRANS.C | n/a |
| `80078400` | `800783B8` | 8 | __main | PSYLINK (linker-generated entry stub) | - |
| `80078408` | `800783C0` | 36 | __SN_ENTRY_POINT,stup2 | PSYLINK (linker-generated entry stub) | - |
| `8007842C` | `800783E4` | 124 | stup1 | PSYLINK (linker-generated entry stub) | - |
| `800784A8` | `80078460` | 28 | stup0 | PSYLINK (linker-generated entry stub) | - |
| `800784C4` | `8007847C` | 412 | SpuClearReverbWorkArea | S_CRWA_LIBSPU_3_7.OBJ:SpuClearReverbWorkArea | PSY-Q 3.7 |
| `80078660` | `80078618` | 660 | _spu_init | SPU_LIBSPU_3_7.OBJ:_spu_init | PSY-Q 3.7 |
| `800788F4` | `800788AC` | 460 | _spu_writeByIO | SPU_LIBSPU_3_7.OBJ:_spu_writeByIO | PSY-Q 3.7 |
| `80078AC0` | `80078A78` | 192 | _spu_FiDMA | SPU_LIBSPU_4_0.OBJ:_spu_FiDMA | PSY-Q 4.0 |
| `80078B80` | `80078B38` | 172 | _spu_Fr_ | SPU_LIBSPU_4_0.OBJ:_spu_Fr_ | PSY-Q 4.0 |
| `80078C2C` | `80078BE4` | 656 | _spu_t | SPU_LIBSPU_3_7.OBJ:_spu_t | PSY-Q 3.7 |
| `80078EBC` | `80078E74` | 136 | _spu_Fw | SPU_LIBSPU_4_0.OBJ:_spu_Fw | PSY-Q 4.0 |
| `80078F44` | `80078EFC` | 104 | _spu_Fr | SPU_LIBSPU_4_0.OBJ:_spu_Fr | PSY-Q 4.0 |
| `80078FAC` | `80078F64` | 72 | _spu_FsetRXX | SPU_LIBSPU_3_3.OBJ:_spu_FsetRXX | PSY-Q 3.3 |
| `80078FF4` | `80078FAC` | 164 | _spu_FsetRXXa | SPU_LIBSPU_3_3.OBJ:_spu_FsetRXXa | PSY-Q 3.3 |
| `80079098` | `80079050` | 60 | _spu_FgetRXXa | SPU_LIBSPU_3_3.OBJ:_spu_FgetRXXa | PSY-Q 3.3 |
| `800790D4` | `8007908C` | 96 | _spu_FsetPCR | SPU_LIBSPU_3_6.OBJ:_spu_FsetPCR | PSY-Q 3.6 |
| `80079134` | `800790EC` | 44 | _spu_FsetDelayW | SPU_LIBSPU_3_6.OBJ:_spu_FsetDelayW | PSY-Q 3.6 |
| `80079160` | `80079118` | 44 | _spu_FsetDelayR | SPU_LIBSPU_3_6.OBJ:_spu_FsetDelayR | PSY-Q 3.6 |
| `8007918C` | `80079144` | 104 | _spu_Fw1ts | SPU_LIBSPU_4_0.OBJ:_spu_Fw1ts | PSY-Q 4.0 |
| `800791F4` | `800791AC` | 248 | _SpuInit | S_INI_LIBSPU_3_7.OBJ:_SpuInit | PSY-Q 3.7 |
| `800792EC` | `800792A4` | 124 | SpuStart | S_INI_LIBSPU_3_7.OBJ:SpuStart | PSY-Q 3.7 |
| `80079368` | `80079320` | 36 | _SpuDataCallback | S_DCB_LIBSPU_3_7.OBJ:_SpuDataCallback | PSY-Q 3.7 |
| `8007938C` | `80079344` | 128 | _SpuIsInAllocateArea | S_M_UTIL_LIBSPU_3_7.OBJ:_SpuIsInAllocateArea | PSY-Q 3.7 |
| `8007940C` | `800793C4` | 140 | _SpuIsInAllocateArea_ | S_M_UTIL_LIBSPU_3_7.OBJ:_SpuIsInAllocateArea_ | PSY-Q 3.7 |
| `80079498` | `80079450` | 508 | SpuSetKey | S_SK_LIBSPU_3_7.OBJ:SpuSetKey | PSY-Q 3.7 |
| `80079694` | `8007964C` | 148 | SpuGetKeyStatus | S_GKS_LIBSPU_3_7.OBJ:SpuGetKeyStatus | PSY-Q 3.7 |
| `80079728` | `800796E0` | 52 | SpuSetTransferMode | S_STM_LIBSPU_3_7.OBJ:SpuSetTransferMode | PSY-Q 3.7 |
| `8007975C` | `80079714` | 996 | SpuGetVoiceAttr | S_GVA_LIBSPU_3_7.OBJ:SpuGetVoiceAttr | PSY-Q 3.7 |
| `80079B40` | `80079AF8` | 144 | _spu_2pitch | S_N2P_LIBSPU_4_0.OBJ:_spu_2pitch | PSY-Q 4.0 |
| `80079BD0` | `80079B88` | 316 | _spu_note2pitch | S_N2P_LIBSPU_4_0.OBJ:_spu_note2pitch | PSY-Q 4.0 |
| `80079D0C` | `80079CC4` | 296 | _spu_pitch2note | S_N2P_LIBSPU_4_0.OBJ:_spu_pitch2note | PSY-Q 4.0 |
| `80079E34` | `80079DEC` | 380 | _SsClose | SSCLOSE_LIBSND_4_0.OBJ:_SsClose | PSY-Q 4.0 |
| `80079FB0` | `80079F68` | 36 | SsSeqClose | SSCLOSE_LIBSND_3_3.OBJ:SsSeqClose | PSY-Q 3.3 |
| `80079FD4` | `80079F8C` | 36 | SsSepClose | SSCLOSE_LIBSND_3_3.OBJ:SsSepClose | PSY-Q 3.3 |
| `80079FF8` | `80079FB0` | 296 | _SsSndSetDecres | Bio2/lib/SSDECRES.C | unknown/custom |
| `8007A120` | `8007A0D8` | 52 | SsSeqSetDecrescendo | Bio2/lib/SSDECRES.C | unknown/custom |
| `8007A154` | `8007A10C` | 52 | SsSepSetDecrescendo | Bio2/lib/SSDECRES.C | unknown/custom |
| `8007A188` | `8007A140` | 248 | _SsSndSetVolData | VOL_LIBSND_4_0.OBJ:_SsSndSetVolData | PSY-Q 4.0 |
| `8007A280` | `8007A238` | 196 | SsEnd | SSEND_LIBSND_3_7.OBJ:SsEnd | PSY-Q 3.7 |
| `8007A344` | `8007A2FC` | 232 | _SsInit | SSINIT_LIBSND_3_7.OBJ:_SsInit | PSY-Q 3.7 |
| `8007A42C` | `8007A3E4` | 48 | SsInit | SSINIT_C_LIBSND_3_5.OBJ:SsInit | PSY-Q 3.5 |
| `8007A45C` | `8007A414` | 32 | SpuInit | S_I_LIBSPU_3_3.OBJ:SpuInit | PSY-Q 3.3 |
| `8007A47C` | `8007A434` | 64 | SsSetLoop | SSLOOP_LIBSND_4_0.OBJ:SsSetLoop | PSY-Q 4.0 |
| `8007A4BC` | `8007A474` | 64 | SsIsEos | SSLOOP_LIBSND_4_0.OBJ:SsIsEos | PSY-Q 4.0 |
| `8007A4FC` | `8007A4B4` | 800 | SsSeqOpen | SSOPENQ_LIBSND_4_0.OBJ:SsSeqOpen | PSY-Q 4.0 |
| `8007A81C` | `8007A7D4` | 120 | _SsContBankChange | CC_0_LIBSND_4_0.OBJ:_SsContBankChange | PSY-Q 4.0 |
| `8007A894` | `8007A84C` | 1064 | _SsContDataEntry | CC_6_LIBSND_4_0.OBJ:_SsContDataEntry | PSY-Q 4.0 |
| `8007ACBC` | `8007AC74` | 208 | _SsContMainVol | CC_7_LIBSND_4_0.OBJ:_SsContMainVol | PSY-Q 4.0 |
| `8007AD8C` | `8007AD44` | 200 | _SsContPanpot | CC_10_LIBSND_4_0.OBJ:_SsContPanpot | PSY-Q 4.0 |
| `8007AE54` | `8007AE0C` | 232 | _SsContExpression | CC_11_LIBSND_4_0.OBJ:_SsContExpression | PSY-Q 4.0 |
| `8007AF3C` | `8007AEF4` | 168 | _SsContDamper | CC_64_LIBSND_4_0.OBJ:_SsContDamper | PSY-Q 4.0 |
| `8007AFE4` | `8007AF9C` | 136 | _SsContExternal | CC_91_LIBSND_4_0.OBJ:_SsContExternal | PSY-Q 4.0 |
| `8007B06C` | `8007B024` | 304 | _SsContNrpn1 | CC_98_LIBSND_4_0.OBJ:_SsContNrpn1 | PSY-Q 4.0 |
| `8007B19C` | `8007B154` | 308 | _SsContNrpn2 | CC_99_LIBSND_4_0.OBJ:_SsContNrpn2 | PSY-Q 4.0 |
| `8007B2D0` | `8007B288` | 112 | _SsContRpn1 | CC_100_LIBSND_4_0.OBJ:_SsContRpn1 | PSY-Q 4.0 |
| `8007B340` | `8007B2F8` | 112 | _SsContRpn2 | CC_101_LIBSND_4_0.OBJ:_SsContRpn2 | PSY-Q 4.0 |
| `8007B3B0` | `8007B368` | 188 | _SsContResetAll | CC_121_LIBSND_4_0.OBJ:_SsContResetAll | PSY-Q 4.0 |
| `8007B46C` | `8007B424` | 144 | _SsSetNrpnVabAttr0 | DE_0_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr0 | PSY-Q 3.6 |
| `8007B4FC` | `8007B4B4` | 188 | _SsSetNrpnVabAttr1 | DE_1_LIBSND_3_7.OBJ:_SsSetNrpnVabAttr1 | PSY-Q 3.7 |
| `8007B5B8` | `8007B570` | 144 | _SsSetNrpnVabAttr2 | DE_2_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr2 | PSY-Q 3.6 |
| `8007B648` | `8007B600` | 144 | _SsSetNrpnVabAttr3 | DE_3_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr3 | PSY-Q 3.6 |
| `8007B6D8` | `8007B690` | 180 | _SsSetNrpnVabAttr4 | DE_4_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr4 | PSY-Q 3.6 |
| `8007B78C` | `8007B744` | 92 | _SsUtResolveADSR | ADSR_LIBSND_3_3.OBJ:_SsUtResolveADSR | PSY-Q 3.3 |
| `8007B7E8` | `8007B7A0` | 160 | _SsUtBuildADSR | CCADSR_LIBSND_4_0.OBJ:_SsUtBuildADSR | PSY-Q 4.0 |
| `8007B888` | `8007B840` | 184 | _SsSetNrpnVabAttr5 | DE_5_LIBSND_3_7.OBJ:_SsSetNrpnVabAttr5 | PSY-Q 3.7 |
| `8007B940` | `8007B8F8` | 176 | _SsSetNrpnVabAttr6 | DE_6_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr6 | PSY-Q 3.6 |
| `8007B9F0` | `8007B9A8` | 176 | _SsSetNrpnVabAttr7 | DE_7_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr7 | PSY-Q 3.6 |
| `8007BAA0` | `8007BA58` | 180 | _SsSetNrpnVabAttr8 | DE_8_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr8 | PSY-Q 3.6 |
| `8007BB54` | `8007BB0C` | 184 | _SsSetNrpnVabAttr9 | DE_9_LIBSND_3_7.OBJ:_SsSetNrpnVabAttr9 | PSY-Q 3.7 |
| `8007BC0C` | `8007BBC4` | 180 | _SsSetNrpnVabAttr10 | DE_10_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr10 | PSY-Q 3.6 |
| `8007BCC0` | `8007BC78` | 168 | _SsSetNrpnVabAttr11 | DE_11_LIBSND_3_7.OBJ:_SsSetNrpnVabAttr11 | PSY-Q 3.7 |
| `8007BD68` | `8007BD20` | 220 | _SsSetNrpnVabAttr12 | DE_12_LIBSND_3_7.OBJ:_SsSetNrpnVabAttr12 | PSY-Q 3.7 |
| `8007BE44` | `8007BDFC` | 160 | _SsSetNrpnVabAttr13 | DE_13_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr13 | PSY-Q 3.6 |
| `8007BEE4` | `8007BE9C` | 160 | _SsSetNrpnVabAttr14 | DE_14_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr14 | PSY-Q 3.6 |
| `8007BF84` | `8007BF3C` | 36 | _SsSetNrpnVabAttr15 | DE_15_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr15 | PSY-Q 3.6 |
| `8007BFA8` | `8007BF60` | 40 | _SsSetNrpnVabAttr16 | DE_16_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr16 | PSY-Q 3.6 |
| `8007BFD0` | `8007BF88` | 36 | _SsSetNrpnVabAttr17 | DE_17_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr17 | PSY-Q 3.6 |
| `8007BFF4` | `8007BFAC` | 36 | _SsSetNrpnVabAttr18 | DE_18_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr18 | PSY-Q 3.6 |
| `8007C018` | `8007BFD0` | 36 | _SsSetNrpnVabAttr19 | DE_19_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr19 | PSY-Q 3.6 |
| `8007C03C` | `8007BFF4` | 176 | _SsSetPitchBend | MIDIBEND_LIBSND_4_0.OBJ:_SsSetPitchBend | PSY-Q 4.0 |
| `8007C0EC` | `8007C0A4` | 568 | _SsSetControlChange | MIDICC_LIBSND_4_0.OBJ:_SsSetControlChange | PSY-Q 4.0 |
| `8007C324` | `8007C2DC` | 464 | _SsGetMetaEvent | MIDIMETA_LIBSND_4_0.OBJ:_SsGetMetaEvent | PSY-Q 4.0 |
| `8007C4F4` | `8007C4AC` | 212 | _SsNoteOn | Bio2/lib/MIDINOTE.C | unknown/custom |
| `8007C5C8` | `8007C580` | 112 | _SsSetProgramChange | MIDIPROG_LIBSND_4_0.OBJ:_SsSetProgramChange | PSY-Q 4.0 |
| `8007C638` | `8007C5F0` | 176 | _SsReadDeltaValue | MIDITIME_LIBSND_4_0.OBJ:_SsReadDeltaValue | PSY-Q 4.0 |
| `8007C6E8` | `8007C6A0` | 844 | _SsInitSoundSeq | SEQINIT_LIBSND_4_0.OBJ:_SsInitSoundSeq | PSY-Q 4.0 |
| `8007CA34` | `8007C9EC` | 208 | _SsSndSetPauseMode | SSPAUSE_LIBSND_4_0.OBJ:_SsSndSetPauseMode | PSY-Q 4.0 |
| `8007CB04` | `8007CABC` | 40 | SsSeqPause | SSPAUSE_LIBSND_3_3.OBJ:SsSeqPause | PSY-Q 3.3 |
| `8007CB2C` | `8007CAE4` | 44 | SsSepPause | SSPAUSE_LIBSND_3_3.OBJ:SsSepPause | PSY-Q 3.3 |
| `8007CB58` | `8007CB10` | 56 | SsSeqPlay | SSPLAY_LIBSND_3_3.OBJ:SsSeqPlay | PSY-Q 3.3 |
| `8007CB90` | `8007CB48` | 56 | SsSepPlay | SSPLAY_LIBSND_3_3.OBJ:SsSepPlay | PSY-Q 3.3 |
| `8007CBC8` | `8007CB80` | 32 | SsQuit | SSINIT_LIBSND_3_3.OBJ:SsQuit | PSY-Q 3.3 |
| `8007CBE8` | `8007CBA0` | 124 | SpuQuit | S_Q_LIBSPU_3_7.OBJ:SpuQuit | PSY-Q 3.7 |
| `8007CC64` | `8007CC1C` | 156 | _SsSndSetReplayMode | SSREPLAY_LIBSND_4_0.OBJ:_SsSndSetReplayMode | PSY-Q 4.0 |
| `8007CD00` | `8007CCB8` | 40 | SsSeqReplay | SSREPLAY_LIBSND_3_3.OBJ:SsSeqReplay | PSY-Q 3.3 |
| `8007CD28` | `8007CCE0` | 44 | SsSepReplay | SSREPLAY_LIBSND_3_3.OBJ:SsSepReplay | PSY-Q 3.3 |
| `8007CD54` | `8007CD0C` | 284 | Snd_SetPlayMode | Bio2/lib/PLAYMODE.C | unknown/custom |
| `8007CE70` | `8007CE28` | 148 | SsSetSerialAttr | SSSATTR_LIBSND_3_7.OBJ:SsSetSerialAttr | PSY-Q 3.7 |
| `8007CF04` | `8007CEBC` | 916 | SpuSetCommonAttr | S_SCA_LIBSPU_3_7.OBJ:SpuSetCommonAttr | PSY-Q 3.7 |
| `8007D298` | `8007D250` | 80 | SsSetMVol | SSSMV_LIBSND_3_7.OBJ:SsSetMVol | PSY-Q 3.7 |
| `8007D2E8` | `8007D2A0` | 136 | SsSetRVol | SSSRV_LIBSND_3_7.OBJ:SsSetRVol | PSY-Q 3.7 |
| `8007D370` | `8007D328` | 120 | SpuSetReverbDepth | S_SRD_LIBSPU_3_5.OBJ:SpuSetReverbDepth | PSY-Q 3.5 |
| `8007D3E8` | `8007D3A0` | 616 | _SsStart | SSSTART_LIBSND_3_7.OBJ:_SsStart | PSY-Q 3.7 |
| `8007D650` | `8007D608` | 32 | SsStart | SSSTART_LIBSND_3_7.OBJ:SsStart | PSY-Q 3.7 |
| `8007D670` | `8007D628` | 32 | SsStart2 | SSINIT_LIBSND_3_3.OBJ:SsStart2 | PSY-Q 3.3 |
| `8007D690` | `8007D648` | 64 | _SsTrapIntrVSync | SSSTART_LIBSND_3_5.OBJ:_SsTrapIntrVSync | PSY-Q 3.5 |
| `8007D6D0` | `8007D688` | 80 | _SsSeqCalledTbyT_1per2 | SSSTART_LIBSND_3_7.OBJ:_SsSeqCalledTbyT_1per2 | PSY-Q 3.7 |
| `8007D720` | `8007D6D8` | 628 | SsSeqCalledTbyT | SSCALL_LIBSND_4_0.OBJ:SsSeqCalledTbyT | PSY-Q 4.0 |
| `8007D994` | `8007D94C` | 800 | _SsSndCrescendo | Bio2/lib/CRES.C | unknown/custom |
| `8007DCB4` | `8007DC6C` | 940 | _SsSndDecrescendo | Bio2/lib/DECRES.C | unknown/custom |
| `8007E060` | `8007E018` | 156 | _SsSndPause | PAUSE_LIBSND_4_0.OBJ:_SsSndPause | PSY-Q 4.0 |
| `8007E0FC` | `8007E0B4` | 44 | _SsSndPlay | PLAY_LIBSND_3_5.OBJ:_SsSndPlay | PSY-Q 3.5 |
| `8007E128` | `8007E0E0` | 264 | _SsSeqPlay | Bio2/lib/MIDIREAD.C | unknown/custom |
| `8007E230` | `8007E1E8` | 580 | _SsSeqGetEof | Bio2/lib/MIDIREAD.C | unknown/custom |
| `8007E474` | `8007E42C` | 932 | _SsGetSeqData | Bio2/lib/MIDIREAD.C | unknown/custom |
| `8007E818` | `8007E7D0` | 252 | _SsSndNextSep | NEXT_LIBSND_4_0.OBJ:_SsSndNextSep | PSY-Q 4.0 |
| `8007E914` | `8007E8CC` | 96 | _SsSndReplay | REPLAY_LIBSND_4_0.OBJ:_SsSndReplay | PSY-Q 4.0 |
| `8007E974` | `8007E92C` | 388 | _SsSndStop | SSSTOP_LIBSND_4_0_Ver_2.OBJ:_SsSndStop | stock(unknown ver) |
| `8007EAF8` | `8007EAB0` | 40 | SsSeqStop | SSSTOP_LIBSND_3_6.OBJ:SsSeqStop | PSY-Q 3.6 |
| `8007EB20` | `8007EAD8` | 44 | SsSepStop | SSSTOP_LIBSND_3_6.OBJ:SsSepStop | PSY-Q 3.6 |
| `8007EB4C` | `8007EB04` | 252 | SsSetSerialVol | SSSV_LIBSND_3_7.OBJ:SsSetSerialVol | PSY-Q 3.7 |
| `8007EC48` | `8007EC00` | 472 | SsSetTableSize | SSTABLE_LIBSND_4_0.OBJ:SsSetTableSize | PSY-Q 4.0 |
| `8007EE20` | `8007EDD8` | 364 | SsSetTickMode | SSTICK_LIBSND_3_7.OBJ:SsSetTickMode | PSY-Q 3.7 |
| `8007EF8C` | `8007EF44` | 140 | _SsSndSetVol | Bio2/lib/SSVOL.C | unknown/custom |
| `8007F018` | `8007EFD0` | 96 | SsSeqSetVol | Bio2/lib/SSVOL.C | unknown/custom |
| `8007F078` | `8007F030` | 140 | SsSepSetVol | Bio2/lib/SSVOL.C | unknown/custom |
| `8007F104` | `8007F0BC` | 52 | SsSeqGetVol | Bio2/lib/SSVOL.C | unknown/custom |
| `8007F138` | `8007F0F0` | 544 | _SsSndTempo | TEMPO_LIBSND_4_0.OBJ:_SsSndTempo | PSY-Q 4.0 |
| `8007F358` | `8007F310` | 288 | SsUtAllKeyOff | Bio2/lib/UT_AKO.C | unknown/custom |
| `8007F478` | `8007F430` | 1548 | sub_8007F478 | Bio2/lib/UT_AKO.C | unknown/custom |
| `8007FA84` | `8007FA3C` | 264 | SsUtGetProgAtr | UT_GPA_LIBSND_3_7.OBJ:SsUtGetProgAtr | PSY-Q 3.7 |
| `8007FB8C` | `8007FB44` | 572 | SsUtGetVagAtr | UT_GVA_LIBSND_3_7.OBJ:SsUtGetVagAtr | PSY-Q 3.7 |
| `8007FDC8` | `8007FD80` | 924 | SsUtKeyOn | LIBSND.LIB:UT_KEY:SsUtKeyOn | custom-built (tools/custom-sdk) |
| `80080164` | `8008011C` | 340 | SsUtKeyOff | Bio2/lib/UT_KEY.C | unknown/custom |
| `800802B8` | `80080270` | 916 | SsUtKeyOnV | LIBSND.LIB:UT_KEYV:SsUtKeyOnV | custom-built (tools/custom-sdk) |
| `8008064C` | `80080604` | 120 | SsUtKeyOffV | Bio2/lib/UT_KEYV.C | unknown/custom |
| `800806C4` | `8008067C` | 64 | SsUtSetReverbDelay | UT_RDEL_LIBSND_3_7.OBJ:SsUtSetReverbDelay | PSY-Q 3.7 |
| `80080704` | `800806BC` | 1272 | SpuSetReverbModeParam | S_SRMP_LIBSPU_3_7.OBJ:SpuSetReverbModeParam | PSY-Q 3.7 |
| `80080BFC` | `80080BB4` | 1232 | _spu_setReverbAttr | S_SRA_LIBSPU_3_7.OBJ:_spu_setReverbAttr | PSY-Q 3.7 |
| `800810CC` | `80081084` | 152 | SsUtSetReverbDepth | UT_RDEP_LIBSND_3_7.OBJ:SsUtSetReverbDepth | PSY-Q 3.7 |
| `80081164` | `8008111C` | 164 | SsUtSetReverbType | UT_REV_LIBSND_3_7.OBJ:SsUtSetReverbType | PSY-Q 3.7 |
| `80081208` | `800811C0` | 16 | SsUtGetReverbType | UT_REV_2.OBJ:SsUtGetReverbType | stock(all versions identical) |
| `80081218` | `800811D0` | 208 | SpuSetReverb | S_SR_LIBSPU_3_7.OBJ:SpuSetReverb | PSY-Q 3.7 |
| `800812E8` | `800812A0` | 64 | SsUtSetReverbFeedback | UT_RFB_LIBSND_3_7.OBJ:SsUtSetReverbFeedback | PSY-Q 3.7 |
| `80081328` | `800812E0` | 32 | SsUtReverbOff | UT_REV_LIBSND_3_3.OBJ:SsUtReverbOff | PSY-Q 3.3 |
| `80081348` | `80081300` | 32 | SsUtReverbOn | UT_RON_LIBSND_3_7.OBJ:SsUtReverbOn | PSY-Q 3.7 |
| `80081368` | `80081320` | 456 | SsUtSetVagAtr | UT_SVA_LIBSND_3_7.OBJ:SsUtSetVagAtr | PSY-Q 3.7 |
| `80081530` | `800814E8` | 60 | SsUtGetDetVVol | Bio2/lib/UT_VVOL.C | unknown/custom |
| `8008156C` | `80081524` | 108 | SsUtSetDetVVol | Bio2/lib/UT_VVOL.C | unknown/custom |
| `800815D8` | `80081590` | 176 | SsUtGetVVol | Bio2/lib/UT_VVOL.C | unknown/custom |
| `80081688` | `80081640` | 140 | SsUtSetVVol | Bio2/lib/UT_VVOL.C | unknown/custom |
| `80081714` | `800816CC` | 96 | SpuGetVoiceVolume | S_GVV_LIBSPU_3_7.OBJ:SpuGetVoiceVolume | PSY-Q 3.7 |
| `80081774` | `8008172C` | 652 | _SsVmAlloc | Bio2/lib/VM_ALOC1.C | unknown/custom |
| `80081A00` | `800819B8` | 36 | SpuSetNoiseVoice | S_SNV_LIBSPU_3_7.OBJ:SpuSetNoiseVoice | PSY-Q 3.7 |
| `80081A24` | `800819DC` | 712 | _SpuSetAnyVoice | Bio2/lib/S_SAV.C | unknown/custom |
| `80081CEC` | `80081CA4` | 528 | _SsVmDoAllocate | Bio2/lib/VM_ALOC2.C | unknown/custom |
| `80081EFC` | `80081EB4` | 16 | _SsVmDamperOff | VM_DOFF_LIBSND_3_7.OBJ:_SsVmDamperOff | PSY-Q 3.7 |
| `80081F0C` | `80081EC4` | 20 | _SsVmDamperOn | VM_DON_LIBSND_3_7.OBJ:_SsVmDamperOn | PSY-Q 3.7 |
| `80081F20` | `80081ED8` | 1084 | _SsVmFlush | Bio2/lib/VM_F.C | unknown/custom |
| `8008235C` | `80082314` | 36 | SpuSetReverbVoice | S_SRV_LIBSPU_3_7.OBJ:SpuSetReverbVoice | PSY-Q 3.7 |
| `80082380` | `80082338` | 28 | SpuGetVoiceEnvelope | S_GVEX_LIBSPU_3_6.OBJ:SpuGetVoiceEnvelope | PSY-Q 3.6 |
| `8008239C` | `80082354` | 800 | _SsVmInit | Bio2/lib/VM_INIT.C | unknown/custom |
| `800826BC` | `80082674` | 84 | SpuInitMalloc | S_M_INIT_LIBSPU_3_3.OBJ:SpuInitMalloc | PSY-Q 3.3 |
| `80082710` | `800826C8` | 44 | _spu_setInTransfer | S_IT_LIBSPU_3_7.OBJ:_spu_setInTransfer | PSY-Q 3.7 |
| `8008273C` | `800826F4` | 24 | _spu_getInTransfer | S_IT_LIBSPU_3_6.OBJ:_spu_getInTransfer | PSY-Q 3.6 |
| `80082754` | `8008270C` | 1412 | _SsVmKeyOn | LIBSND.LIB:VM_KEY:_SsVmKeyOn | custom-built (tools/custom-sdk) |
| `80082CD8` | `80082C90` | 332 | _SsVmKeyOff | Bio2/lib/VM_KEY.C | unknown/custom |
| `80082E24` | `80082DDC` | 236 | _SsVmSeKeyOn | VM_KEY_LIBSND_3_7.OBJ:_SsVmSeKeyOn | PSY-Q 3.7 |
| `80082F10` | `80082EC8` | 52 | _SsVmSeKeyOff | Bio2/lib/VM_KEY.C | unknown/custom |
| `80082F44` | `80082EFC` | 8 | KeyOnCheck | Bio2/lib/VM_KEY.C | unknown/custom |
| `80082F4C` | `80082F04` | 196 | note2pitch | VM_N2P_LIBSND_3_7.OBJ:note2pitch | PSY-Q 3.7 |
| `80083010` | `80082FC8` | 252 | note2pitch2 | VM_N2P_LIBSND_3_7.OBJ:note2pitch2 | PSY-Q 3.7 |
| `8008310C` | `800830C4` | 1244 | vmNoiseOn | LIBSND.LIB:VM_NO1:vmNoiseOn | custom-built (tools/custom-sdk) |
| `800835E8` | `800835A0` | 80 | SpuSetNoiseClock | S_SNC_LIBSPU_3_7.OBJ:SpuSetNoiseClock | PSY-Q 3.7 |
| `80083638` | `800835F0` | 88 | sub_80083638 | Bio2/lib/VM_NOWOF.C | unknown/custom |
| `80083690` | `80083648` | 208 | _SsVmKeyOffNow | Bio2/lib/VM_NOWOF.C | unknown/custom |
| `80083760` | `80083718` | 1228 | _SsVmKeyOnNow | LIBSND.LIB:VM_NOWON:_SsVmKeyOnNow | custom-built (tools/custom-sdk) |
| `80083C2C` | `80083BE4` | 512 | _SsVmPBVoice | Bio2/lib/VM_PB.C | unknown/custom |
| `80083E2C` | `80083DE4` | 240 | _SsVmPitchBend | Bio2/lib/VM_PB.C | unknown/custom |
| `80083F1C` | `80083ED4` | 116 | _SsVmSetProgVol | VM_PROG_LIBSND_3_7.OBJ:_SsVmSetProgVol | PSY-Q 3.7 |
| `80083F90` | `80083F48` | 84 | _SsVmGetProgVol | VM_PROG_LIBSND_3_7.OBJ:_SsVmGetProgVol | PSY-Q 3.7 |
| `80083FE4` | `80083F9C` | 116 | _SsVmSetProgPan | VM_PROG_LIBSND_3_7.OBJ:_SsVmSetProgPan | PSY-Q 3.7 |
| `80084058` | `80084010` | 84 | _SsVmGetProgPan | VM_PROG_LIBSND_3_7.OBJ:_SsVmGetProgPan | PSY-Q 3.7 |
| `800840AC` | `80084064` | 1340 | _SsVmSetSeqVol | LIBSND.LIB:VM_SEQ:_SsVmSetSeqVol | custom-built (tools/custom-sdk) |
| `800845E8` | `800845A0` | 100 | _SsVmGetSeqVol | VM_SEQ_LIBSND_4_0.OBJ:_SsVmGetSeqVol | PSY-Q 4.0 |
| `8008464C` | `80084604` | 72 | _SsVmGetSeqLVol | VM_SEQ_LIBSND_4_0.OBJ:_SsVmGetSeqLVol | PSY-Q 4.0 |
| `80084694` | `8008464C` | 72 | _SsVmGetSeqRVol | VM_SEQ_LIBSND_4_0.OBJ:_SsVmGetSeqRVol | PSY-Q 4.0 |
| `800846DC` | `80084694` | 156 | _SsVmSeqKeyOff | LIBSND.LIB:VM_SEQ:_SsVmSeqKeyOff | custom-built (tools/custom-sdk) |
| `80084778` | `80084730` | 180 | _SsVmSelectToneAndVag | VM_STAV_LIBSND_3_7.OBJ:_SsVmSelectToneAndVag | PSY-Q 3.7 |
| `8008482C` | `800847E4` | 1404 | _SsVmSetVol | LIBSND.LIB:VM_VOL:_SsVmSetVol | custom-patch (binary byte-patch in tools/sdklibbuild.c; no Bio2/lib source file) |
| `80084DA8` | `80084D60` | 196 | _SsVmVSetUp | VM_VSU_LIBSND_3_7.OBJ:_SsVmVSetUp | PSY-Q 3.7 |
| `80084E6C` | `80084E24` | 20 | SsSetMono | VS_MONO_LIBSND_3_7.OBJ:SsSetMono | PSY-Q 3.7 |
| `80084E80` | `80084E38` | 16 | SsSetStereo | VS_MONO_LIBSND_2_6.OBJ:SsSetStereo | PSY-Q 2.6 |
| `80084E90` | `80084E48` | 48 | SsSetReservedVoice | VS_SRV_LIBSND_3_7.OBJ:SsSetReservedVoice | PSY-Q 3.7 |
| `80084EC0` | `80084E78` | 132 | SsVabClose | VS_VAB_LIBSND_3_7.OBJ:SsVabClose | PSY-Q 3.7 |
| `80084F44` | `80084EFC` | 124 | SpuFree | S_M_F_LIBSPU_3_3.OBJ:SpuFree | PSY-Q 3.3 |
| `80084FC0` | `80084F78` | 776 | _spu_gcSPU | S_M_INT_LIBSPU_3_7.OBJ:_spu_gcSPU | PSY-Q 3.7 |
| `800852C8` | `80085280` | 112 | SsVabFakeBody | VS_VFB_LIBSND_3_7.OBJ:SsVabFakeBody | PSY-Q 3.7 |
| `80085338` | `800852F0` | 48 | SsVabOpenHead | VS_VH_LIBSND_2_6.OBJ:SsVabOpenHead | PSY-Q 2.6 |
| `80085368` | `80085320` | 48 | SsVabOpenHeadSticky | VS_VH_LIBSND_3_7.OBJ:SsVabOpenHeadSticky | PSY-Q 3.7 |
| `80085398` | `80085350` | 48 | SsVabFakeHead | VS_VH_LIBSND_3_7.OBJ:SsVabFakeHead | PSY-Q 3.7 |
| `800853C8` | `80085380` | 988 | SsVabOpenHeadWithMode | VS_VH_LIBSND_3_7.OBJ:SsVabOpenHeadWithMode | PSY-Q 3.7 |
| `800857A4` | `8008575C` | 712 | SpuMalloc | S_M_M_LIBSPU_3_7.OBJ:SpuMalloc | PSY-Q 3.7 |
| `80085A6C` | `80085A24` | 192 | SsVabTransBody | VS_VTB_LIBSND_3_7.OBJ:SsVabTransBody | PSY-Q 3.7 |
| `80085B2C` | `80085AE4` | 96 | SpuWrite | S_W_LIBSPU_3_6.OBJ:SpuWrite | PSY-Q 3.6 |
| `80085B8C` | `80085B44` | 88 | SpuSetTransferStartAddr | S_STSA_LIBSPU_3_7.OBJ:SpuSetTransferStartAddr | PSY-Q 3.7 |
| `80085BE4` | `80085B9C` | 352 | SsVabTransBodyPartly | VS_VTBP_LIBSND_3_7.OBJ:SsVabTransBodyPartly | PSY-Q 3.7 |
| `80085D44` | `80085CFC` | 140 | SpuWritePartly | S_WP_LIBSPU_3_6.OBJ:SpuWritePartly | PSY-Q 3.6 |
| `80085DD0` | `80085D88` | 40 | SsVabTransCompleted | VS_VTC_LIBSND_2_6.OBJ:SsVabTransCompleted | PSY-Q 2.6 |
| `80085DF8` | `80085DB0` | 168 | SpuIsTransferCompleted | S_ITC_LIBSPU_3_7.OBJ:SpuIsTransferCompleted | PSY-Q 3.7 |
| `80085EA0` | `80085E58` | 328 | VSync | VSYNC_LIBETC_3_7.OBJ:VSync | PSY-Q 3.7 |
| `80085FE8` | `80085FA0` | 156 | v_wait | VSYNC_LIBETC_3_7.OBJ:v_wait | PSY-Q 3.7 |
| `80086084` | `8008603C` | 48 | ResetCallback | INTR_LIBETC_3_3.OBJ:ResetCallback | PSY-Q 3.3 |
| `800860B4` | `8008606C` | 48 | InterruptCallback | INTR_LIBETC_3_3.OBJ:InterruptCallback | PSY-Q 3.3 |
| `800860E4` | `8008609C` | 48 | DMACallback | INTR_LIBETC_3_3.OBJ:DMACallback | PSY-Q 3.3 |
| `80086114` | `800860CC` | 52 | VSyncCallback | INTR_LIBETC_3_7.OBJ:VSyncCallback | PSY-Q 3.7 |
| `80086148` | `80086100` | 48 | VSyncCallbacks | INTR_LIBETC_3_3.OBJ:VSyncCallbacks | PSY-Q 3.3 |
| `80086178` | `80086130` | 48 | StopCallback | INTR_LIBETC_3_3.OBJ:StopCallback | PSY-Q 3.3 |
| `800861A8` | `80086160` | 48 | RestartCallback | INTR_LIBETC_3_3.OBJ:RestartCallback | PSY-Q 3.3 |
| `800861D8` | `80086190` | 16 | CheckCallback | INTR_LIBETC_2_6.OBJ:CheckCallback | PSY-Q 2.6 |
| `800861E8` | `800861A0` | 24 | GetIntrMask | INTR_LIBETC_3_3.OBJ:GetIntrMask | PSY-Q 3.3 |
| `80086200` | `800861B8` | 28 | SetIntrMask | INTR_LIBETC_3_3.OBJ:SetIntrMask | PSY-Q 3.3 |
| `8008621C` | `800861D4` | 220 | startIntr | INTR_LIBETC_3_7.OBJ:startIntr | PSY-Q 3.7 |
| `800862F8` | `800862B0` | 488 | trapIntr | INTR_LIBETC_3_7.OBJ:trapIntr | PSY-Q 3.7 |
| `800864E0` | `80086498` | 340 | setIntr | INTR_LIBETC_3_7.OBJ:setIntr | PSY-Q 3.7 |
| `80086634` | `800865EC` | 172 | stopIntr | INTR_LIBETC_3_5.OBJ:stopIntr | PSY-Q 3.5 |
| `800866E0` | `80086698` | 136 | restartIntr | INTR_LIBETC_3_7.OBJ:restartIntr | PSY-Q 3.7 |
| `80086768` | `80086720` | 44 | memclr | INTR_DMA_LIBETC_3_3.OBJ:memclr | PSY-Q 3.3 |
| `80086794` | `8008674C` | 88 | startIntrVSync | INTR_VB_LIBETC_3_7.OBJ:startIntrVSync | PSY-Q 3.7 |
| `800867EC` | `800867A4` | 120 | trapIntrVSync | INTR_VB_LIBETC_3_7.OBJ:trapIntrVSync | PSY-Q 3.7 |
| `80086864` | `8008681C` | 44 | setIntrVSync | INTR_VB_LIBETC_3_3.OBJ:setIntrVSync | PSY-Q 3.3 |
| `80086890` | `80086848` | 44 | memclr | INTR_DMA_LIBETC_3_3.OBJ:memclr | PSY-Q 3.3 |
| `800868BC` | `80086874` | 80 | startIntrDMA | INTR_DMA_LIBETC_3_7.OBJ:startIntrDMA | PSY-Q 3.7 |
| `8008690C` | `800868C4` | 388 | trapIntrDMA | INTR_DMA_LIBETC_3_7.OBJ:trapIntrDMA | PSY-Q 3.7 |
| `80086A90` | `80086A48` | 168 | setIntrDMA | INTR_DMA_LIBETC_3_7.OBJ:setIntrDMA | PSY-Q 3.7 |
| `80086B38` | `80086AF0` | 44 | memclr | INTR_DMA_LIBETC_3_3.OBJ:memclr | PSY-Q 3.3 |
| `80086B64` | `80086B1C` | 24 | SetVideoMode | VMODE_LIBETC_3_3.OBJ:SetVideoMode | PSY-Q 3.3 |
| `80086B7C` | `80086B34` | 16 | GetVideoMode | VMODE_LIBETC_3_3.OBJ:GetVideoMode | PSY-Q 3.3 |
| `80086B8C` | `80086B44` | 48 | StSetRing | CDROM_LIBCD_3_3.OBJ:StSetRing | PSY-Q 3.3 |
| `80086BBC` | `80086B74` | 96 | StClearRing | C_002_LIBCD_3_3.OBJ:StClearRing | PSY-Q 3.3 |
| `80086C1C` | `80086BD4` | 132 | StUnSetRing | C_003_LIBCD_4_0.OBJ:StUnSetRing | PSY-Q 4.0 |
| `80086CA0` | `80086C58` | 16 | CdStatus | SYS_LIBCD_3_3.OBJ:CdStatus | PSY-Q 3.3 |
| `80086CB0` | `80086C68` | 16 | CdMode | SYS_LIBCD_3_5.OBJ:CdMode | PSY-Q 3.5 |
| `80086CC0` | `80086C78` | 16 | CdLastCom | SYS_LIBCD_3_3.OBJ:CdLastCom | PSY-Q 3.3 |
| `80086CD0` | `80086C88` | 16 | CdLastPos | SYS_LIBCD_3_5.OBJ:CdLastPos | PSY-Q 3.5 |
| `80086CE0` | `80086C98` | 108 | CdReset | SYS_LIBCD_3_7.OBJ:CdReset | PSY-Q 3.7 |
| `80086D4C` | `80086D04` | 32 | CdFlush | SYS_LIBCD_3_3.OBJ:CdFlush | PSY-Q 3.3 |
| `80086D6C` | `80086D24` | 24 | CdSetDebug | SYS_LIBCD_2_6.OBJ:CdSetDebug | PSY-Q 2.6 |
| `80086D84` | `80086D3C` | 52 | CdComstr | SYS_LIBCD_3_5_2.OBJ:CdComstr | PSY-Q 3.5.2 |
| `80086DB8` | `80086D70` | 52 | CdIntstr | SYS_LIBCD_3_5_2.OBJ:CdIntstr | PSY-Q 3.5.2 |
| `80086DEC` | `80086DA4` | 32 | CdSync | SYS_LIBCD_3_3.OBJ:CdSync | PSY-Q 3.3 |
| `80086E0C` | `80086DC4` | 32 | CdReady | SYS_LIBCD_3_3.OBJ:CdReady | PSY-Q 3.3 |
| `80086E2C` | `80086DE4` | 24 | CdSyncCallback | SYS_LIBCD_2_6.OBJ:CdSyncCallback | PSY-Q 2.6 |
| `80086E44` | `80086DFC` | 24 | CdReadyCallback | SYS_LIBCD_2_6.OBJ:CdReadyCallback | PSY-Q 2.6 |
| `80086E5C` | `80086E14` | 312 | CdControl | SYS_LIBCD_3_7.OBJ:CdControl | PSY-Q 3.7 |
| `80086F94` | `80086F4C` | 300 | CdControlF | SYS_LIBCD_3_7.OBJ:CdControlF | PSY-Q 3.7 |
| `800870C0` | `80087078` | 324 | CdControlB | SYS_LIBCD_3_7.OBJ:CdControlB | PSY-Q 3.7 |
| `80087204` | `800871BC` | 32 | CdMix | SYS_LIBCD_3_7.OBJ:CdMix | PSY-Q 3.7 |
| `80087224` | `800871DC` | 32 | CdGetSector | SYS_LIBCD_2_6.OBJ:CdGetSector | PSY-Q 2.6 |
| `80087244` | `800871FC` | 32 | CdGetSector2 | SYS_LIBCD_4_0.OBJ:CdGetSector2 | PSY-Q 4.0 |
| `80087264` | `8008721C` | 36 | CdDataCallback | SYS_LIBCD_3_7.OBJ:CdDataCallback | PSY-Q 3.7 |
| `80087288` | `80087240` | 32 | CdDataSync | SYS_LIBCD_3_3.OBJ:CdDataSync | PSY-Q 3.3 |
| `800872A8` | `80087260` | 260 | CdIntToPos | SYS_LIBCD_3_7.OBJ:CdIntToPos | PSY-Q 3.7 |
| `800873AC` | `80087364` | 128 | CdPosToInt | CDSYS.OBJ:CdPosToInt | stock(all versions identical) |
| `8008742C` | `800873E4` | 1416 | getintr | BIOS_LIBCD_3_7.OBJ:getintr | PSY-Q 3.7 |
| `800879B4` | `8008796C` | 640 | CD_sync | BIOS_LIBCD_3_7.OBJ:CD_sync | PSY-Q 3.7 |
| `80087C34` | `80087BEC` | 716 | CD_ready | BIOS_LIBCD_3_7.OBJ:CD_ready | PSY-Q 3.7 |
| `80087F00` | `80087EB8` | 1052 | CD_cw | BIOS_LIBCD_3_7.OBJ:CD_cw | PSY-Q 3.7 |
| `8008831C` | `800882D4` | 136 | CD_vol | BIOS_1.OBJ:CD_vol | stock(all versions identical) |
| `800883A4` | `8008835C` | 224 | CD_flush | BIOS_LIBCD_3_7.OBJ:CD_flush | PSY-Q 3.7 |
| `80088484` | `8008843C` | 244 | CD_initvol | BIOS_LIBCD_3_7.OBJ:CD_initvol | PSY-Q 3.7 |
| `80088578` | `80088530` | 80 | CD_initintr | BIOS_LIBCD_3_7.OBJ:CD_initintr | PSY-Q 3.7 |
| `800885C8` | `80088580` | 492 | CD_init | BIOS_LIBCD_3_7.OBJ:CD_init | PSY-Q 3.7 |
| `800887B4` | `8008876C` | 364 | CD_datasync | BIOS_LIBCD_3_7.OBJ:CD_datasync | PSY-Q 3.7 |
| `80088920` | `800888D8` | 256 | CD_getsector | BIOS_LIBCD_3_7.OBJ:CD_getsector | PSY-Q 3.7 |
| `80088A20` | `800889D8` | 240 | CD_getsector2 | BIOS_LIBCD_4_0.OBJ:CD_getsector2 | PSY-Q 4.0 |
| `80088B10` | `80088AC8` | 16 | CD_set_test_parmnum | BIOS_LIBCD_2_6.OBJ:CD_set_test_parmnum | PSY-Q 2.6 |
| `80088B20` | `80088AD8` | 228 | callback | BIOS_LIBCD_3_7.OBJ:callback | PSY-Q 3.7 |
| `80088C04` | `80088BBC` | 136 | StSetStream | C_005_LIBCD_3_7.OBJ:StSetStream | PSY-Q 3.7 |
| `80088C8C` | `80088C44` | 184 | StFreeRing | C_007_LIBCD_3_7.OBJ:StFreeRing | PSY-Q 3.7 |
| `80088D44` | `80088CFC` | 60 | init_ring_status | C_008_LIBCD_3_7.OBJ:init_ring_status | PSY-Q 3.7 |
| `80088D80` | `80088D38` | 196 | StGetNext | C_009_LIBCD_3_7.OBJ:StGetNext | PSY-Q 3.7 |
| `80088E44` | `80088DFC` | 32 | StSetMask | CDROM_LIBCD_2_6.OBJ:StSetMask | PSY-Q 2.6 |
| `80088E64` | `80088E1C` | 2416 | StCdInterrupt | C_011_LIBCD_3_7.OBJ:StCdInterrupt | PSY-Q 3.7 |
| `800897D4` | `8008978C` | 52 | mem2mem | C_011_LIBCD_3_3.OBJ:mem2mem | PSY-Q 3.3 |
| `80089808` | `800897C0` | 444 | dma_execute | C_011_LIBCD_3_7.OBJ:dma_execute | PSY-Q 3.7 |
| `800899C4` | `8008997C` | 144 | data_ready_callback | C_004_LIBCD_3_7.OBJ:data_ready_callback | PSY-Q 3.7 |
| `80089A54` | `80089A0C` | 96 | StGetBackloc | C_004_LIBCD_3_5.OBJ:StGetBackloc | PSY-Q 3.5 |
| `80089AB4` | `80089A6C` | 48 | CQ_clear_queue | DSSYS_2_LIBDS_4_0.OBJ:CQ_clear_queue | PSY-Q 4.0 |
| `80089AE4` | `80089A9C` | 240 | CQ_delete_command | DSSYS_2_LIBDS_4_0.OBJ:CQ_delete_command | PSY-Q 4.0 |
| `80089BD4` | `80089B8C` | 88 | CQ_last_queue | DSSYS_2_LIBDS_4_0.OBJ:CQ_last_queue | PSY-Q 4.0 |
| `80089C2C` | `80089BE4` | 436 | CQ_error_flush | DSSYS_2_LIBDS_4_0.OBJ:CQ_error_flush | PSY-Q 4.0 |
| `80089DE0` | `80089D98` | 120 | CQ_execute | DSSYS_2_LIBDS_4_0.OBJ:CQ_execute | PSY-Q 4.0 |
| `80089E58` | `80089E10` | 552 | CQ_sync_system | DSSYS_2_LIBDS_4_0.OBJ:CQ_sync_system | PSY-Q 4.0 |
| `8008A080` | `8008A038` | 144 | CQ_add_result | DSSYS_2_LIBDS_4_0.OBJ:CQ_add_result | PSY-Q 4.0 |
| `8008A110` | `8008A0C8` | 324 | DsInit | DSSYS_2_LIBDS_4_0.OBJ:DsInit | PSY-Q 4.0 |
| `8008A254` | `8008A20C` | 268 | DsReset | DSSYS_2_LIBDS_4_0.OBJ:DsReset | PSY-Q 4.0 |
| `8008A360` | `8008A318` | 32 | DsClose | D2_001.OBJ:DsClose | stock(all versions identical) |
| `8008A380` | `8008A338` | 552 | DsCommand | DSSYS_2_LIBDS_4_0.OBJ:DsCommand | PSY-Q 4.0 |
| `8008A5A8` | `8008A560` | 796 | DsPacket | DSSYS_2_LIBDS_4_0.OBJ:DsPacket | PSY-Q 4.0 |
| `8008A8C4` | `8008A87C` | 512 | DsSync | DSSYS_2_LIBDS_4_0.OBJ:DsSync | PSY-Q 4.0 |
| `8008AAC4` | `8008AA7C` | 176 | DsReady | DSSYS_2_LIBDS_4_0.OBJ:DsReady | PSY-Q 4.0 |
| `8008AB74` | `8008AB2C` | 144 | DsFlush | DSSYS_2_LIBDS_4_0.OBJ:DsFlush | PSY-Q 4.0 |
| `8008AC04` | `8008ABBC` | 80 | DsSystemStatus | DSSYS_2_LIBDS_4_0.OBJ:DsSystemStatus | PSY-Q 4.0 |
| `8008AC54` | `8008AC0C` | 16 | DsQueueLen | DSSYS_2_LIBDS_4_0.OBJ:DsQueueLen | PSY-Q 4.0 |
| `8008AC64` | `8008AC1C` | 32 | DsStatus | D2_002.OBJ:DsStatus | stock(all versions identical) |
| `8008AC84` | `8008AC3C` | 32 | DsShellOpen | D2_003.OBJ:DsShellOpen | stock(all versions identical) |
| `8008ACA4` | `8008AC5C` | 32 | DsLastCom | D2_004.OBJ:DsLastCom | stock(all versions identical) |
| `8008ACC4` | `8008AC7C` | 168 | CQ_vsync_system | DSSYS_2_LIBDS_4_0.OBJ:CQ_vsync_system | PSY-Q 4.0 |
| `8008AD6C` | `8008AD24` | 252 | CQ_ready_system | DSSYS_2_LIBDS_4_0.OBJ:CQ_ready_system | PSY-Q 4.0 |
| `8008AE68` | `8008AE20` | 156 | DS_init | DSSYS_1_LIBDS_4_0.OBJ:DS_init | PSY-Q 4.0 |
| `8008AF04` | `8008AEBC` | 272 | DS_reset_members | DSSYS_1_LIBDS_4_0.OBJ:DS_reset_members | PSY-Q 4.0 |
| `8008B014` | `8008AFCC` | 68 | DS_close | DSSYS_1_LIBDS_4_0.OBJ:DS_close | PSY-Q 4.0 |
| `8008B058` | `8008B010` | 132 | DS_cw | DSSYS_1_LIBDS_4_0.OBJ:DS_cw | PSY-Q 4.0 |
| `8008B0DC` | `8008B094` | 16 | DS_vsync_callback | DSSYS_1_LIBDS_4_0.OBJ:DS_vsync_callback | PSY-Q 4.0 |
| `8008B0EC` | `8008B0A4` | 16 | DS_sync_callback | DSSYS_1_LIBDS_4_0.OBJ:DS_sync_callback | PSY-Q 4.0 |
| `8008B0FC` | `8008B0B4` | 16 | DS_ready_callback | DSSYS_1_LIBDS_4_0.OBJ:DS_ready_callback | PSY-Q 4.0 |
| `8008B10C` | `8008B0C4` | 24 | DS_system_status | DSSYS_1_LIBDS_4_0.OBJ:DS_system_status | PSY-Q 4.0 |
| `8008B124` | `8008B0DC` | 16 | DS_lastcom | DSSYS_1_LIBDS_4_0.OBJ:DS_lastcom | PSY-Q 4.0 |
| `8008B134` | `8008B0EC` | 16 | DS_lastmode | DSSYS_1_LIBDS_4_0.OBJ:DS_lastmode | PSY-Q 4.0 |
| `8008B144` | `8008B0FC` | 16 | DS_lastpos | DSSYS_1_LIBDS_4_0.OBJ:DS_lastpos | PSY-Q 4.0 |
| `8008B154` | `8008B10C` | 16 | DS_lastseek | DSSYS_1_LIBDS_4_0.OBJ:DS_lastseek | PSY-Q 4.0 |
| `8008B164` | `8008B11C` | 16 | DS_lastread | DSSYS_1_LIBDS_4_0.OBJ:DS_lastread | PSY-Q 4.0 |
| `8008B174` | `8008B12C` | 16 | DS_status | DSSYS_1_LIBDS_4_0.OBJ:DS_status | PSY-Q 4.0 |
| `8008B184` | `8008B13C` | 36 | DS_sync | DSSYS_1_LIBDS_4_0.OBJ:DS_sync | PSY-Q 4.0 |
| `8008B1A8` | `8008B160` | 36 | DS_ready | DSSYS_1_LIBDS_4_0.OBJ:DS_ready | PSY-Q 4.0 |
| `8008B1CC` | `8008B184` | 16 | DS_shell_open | DSSYS_1_LIBDS_4_0.OBJ:DS_shell_open | PSY-Q 4.0 |
| `8008B1DC` | `8008B194` | 288 | DS_cw_root | DSSYS_1_LIBDS_4_0.OBJ:DS_cw_root | PSY-Q 4.0 |
| `8008B2FC` | `8008B2B4` | 752 | DS_vsync_system | DSSYS_1_LIBDS_4_0.OBJ:DS_vsync_system | PSY-Q 4.0 |
| `8008B5EC` | `8008B5A4` | 244 | DS_sync_system | DSSYS_1_LIBDS_4_0.OBJ:DS_sync_system | PSY-Q 4.0 |
| `8008B6E0` | `8008B698` | 504 | DS_sync_for_user | DSSYS_1_LIBDS_4_0.OBJ:DS_sync_for_user | PSY-Q 4.0 |
| `8008B8D8` | `8008B890` | 392 | DS_sync_for_system | DSSYS_1_LIBDS_4_0.OBJ:DS_sync_for_system | PSY-Q 4.0 |
| `8008BA60` | `8008BA18` | 272 | DS_sync_for_void | DSSYS_1_LIBDS_4_0.OBJ:DS_sync_for_void | PSY-Q 4.0 |
| `8008BB70` | `8008BB28` | 204 | DS_ready_system | DSSYS_1_LIBDS_4_0.OBJ:DS_ready_system | PSY-Q 4.0 |
| `8008BC3C` | `8008BBF4` | 128 | DS_scan_result | DSSYS_1_LIBDS_4_0.OBJ:DS_scan_result | PSY-Q 4.0 |
| `8008BCBC` | `8008BC74` | 96 | DS_stop | DSSYS_1_LIBDS_4_0.OBJ:DS_stop | PSY-Q 4.0 |
| `8008BD1C` | `8008BCD4` | 20 | DS_restart | DSSYS_1_LIBDS_4_0.OBJ:DS_restart | PSY-Q 4.0 |
| `8008BD30` | `8008BCE8` | 16 | DS_system_active | DSSYS_1_LIBDS_4_0.OBJ:DS_system_active | PSY-Q 4.0 |
| `8008BD40` | `8008BCF8` | 72 | parcpy | DSSYS_1_LIBDS_4_0.OBJ:parcpy | PSY-Q 4.0 |
| `8008BD88` | `8008BD40` | 72 | rescpy | DSSYS_1_LIBDS_4_0.OBJ:rescpy | PSY-Q 4.0 |
| `8008BDD0` | `8008BD88` | 236 | tipDsSystem | DSSYS_1_LIBDS_4_0.OBJ:tipDsSystem | PSY-Q 4.0 |
| `8008BEBC` | `8008BE74` | 32 | DsMix | DSSYS_3_LIBDS_4_0.OBJ:DsMix | PSY-Q 4.0 |
| `8008BEDC` | `8008BE94` | 32 | DsGetSector | D3_002.OBJ:DsGetSector | stock(all versions identical) |
| `8008BEFC` | `8008BEB4` | 32 | DsGetSector2 | D3_003.OBJ:DsGetSector2 | stock(all versions identical) |
| `8008BF1C` | `8008BED4` | 32 | DsDataSync | D3_004.OBJ:DsDataSync | stock(all versions identical) |
| `8008BF3C` | `8008BEF4` | 260 | DsIntToPos | DSSYS_3_LIBDS_4_0.OBJ:DsIntToPos | PSY-Q 4.0 |
| `8008C040` | `8008BFF8` | 128 | DsPosToInt | D3_006.OBJ:DsPosToInt | stock(all versions identical) |
| `8008C0C0` | `8008C078` | 24 | DsSetDebug | DSSYS_3_LIBDS_4_0.OBJ:DsSetDebug | PSY-Q 4.0 |
| `8008C0D8` | `8008C090` | 88 | DsLastPos | DSSYS_3_LIBDS_4_0.OBJ:DsLastPos | PSY-Q 4.0 |
| `8008C130` | `8008C0E8` | 40 | DsControlF | DSSYS_4_LIBDS_4_0.OBJ:DsControlF | PSY-Q 4.0 |
| `8008C158` | `8008C110` | 108 | DsControl | DSSYS_4_LIBDS_4_0.OBJ:DsControl | PSY-Q 4.0 |
| `8008C1C4` | `8008C17C` | 108 | DsControlB | DSSYS_4_LIBDS_4_0.OBJ:DsControlB | PSY-Q 4.0 |
| `8008C230` | `8008C1E8` | 272 | DsRead | DSREAD_LIBDS_4_0.OBJ:DsRead | PSY-Q 4.0 |
| `8008C340` | `8008C2F8` | 52 | DS_read_cbsync | DSREAD_LIBDS_4_0.OBJ:DS_read_cbsync | PSY-Q 4.0 |
| `8008C374` | `8008C32C` | 448 | DS_read_cbready | DSREAD_LIBDS_4_0.OBJ:DS_read_cbready | PSY-Q 4.0 |
| `8008C534` | `8008C4EC` | 244 | DS_read_cbdata | DSREAD_LIBDS_4_0.OBJ:DS_read_cbdata | PSY-Q 4.0 |
| `8008C628` | `8008C5E0` | 116 | DsReadSync | DSREAD_LIBDS_4_0.OBJ:DsReadSync | PSY-Q 4.0 |
| `8008C69C` | `8008C654` | 24 | DsReadCallback | DSREAD_LIBDS_4_0.OBJ:DsReadCallback | PSY-Q 4.0 |
| `8008C6B4` | `8008C66C` | 124 | DsReadBreak | DSREAD_LIBDS_4_0.OBJ:DsReadBreak | PSY-Q 4.0 |
| `8008C730` | `8008C6E8` | 28 | DsReadMode | DSREAD_LIBDS_4_0.OBJ:DsReadMode | PSY-Q 4.0 |
| `8008C74C` | `8008C704` | 224 | DsRead2 | DSREAD2_LIBDS_4_0.OBJ:DsRead2 | PSY-Q 4.0 |
| `8008C82C` | `8008C7E4` | 32 | atol | ATOI_1.OBJ:atol | stock(all versions identical) |
| `8008C84C` | `8008C804` | 140 | DsStartReadySystem | DSREADY_LIBDS_4_0.OBJ:DsStartReadySystem | PSY-Q 4.0 |
| `8008C8D8` | `8008C890` | 96 | DsEndReadySystem | DSREADY_LIBDS_4_0.OBJ:DsEndReadySystem | PSY-Q 4.0 |
| `8008C938` | `8008C8F0` | 652 | ER_cbready | DSREADY_LIBDS_4_0.OBJ:ER_cbready | PSY-Q 4.0 |
| `8008CBC4` | `8008CB7C` | 128 | ER_retry | DSREADY_LIBDS_4_0.OBJ:ER_retry | PSY-Q 4.0 |
| `8008CC44` | `8008CBFC` | 52 | ER_cbsync | DSREADY_LIBDS_4_0.OBJ:ER_cbsync | PSY-Q 4.0 |
| `8008CC78` | `8008CC30` | 20 | DsSyncCallback | DSCB_LIBDS_4_0.OBJ:DsSyncCallback | PSY-Q 4.0 |
| `8008CC8C` | `8008CC44` | 20 | DsReadyCallback | DSCB_LIBDS_4_0.OBJ:DsReadyCallback | PSY-Q 4.0 |
| `8008CCA0` | `8008CC58` | 36 | DsDataCallback | DSCB_LIBDS_4_0.OBJ:DsDataCallback | PSY-Q 4.0 |
| `8008CCC4` | `8008CC7C` | 60 | rsin | GEO_00_LIBGTE_3_5.OBJ:rsin | PSY-Q 3.5 |
| `8008CD00` | `8008CCB8` | 144 | sin_1 | GEO_00_LIBGTE_3_7.OBJ:sin_1 | PSY-Q 3.7 |
| `8008CD90` | `8008CD48` | 160 | rcos | GEO_01_LIBGTE_3_7.OBJ:rcos | PSY-Q 3.7 |
| `8008CE30` | `8008CDE8` | 288 | MatrixNormal_0 | GEO_03_LIBGTE_3_7.OBJ:MatrixNormal_0 | PSY-Q 3.7 |
| `8008CF50` | `8008CF08` | 288 | MatrixNormal_1 | GEO_03_LIBGTE_3_7.OBJ:MatrixNormal_1 | PSY-Q 3.7 |
| `8008D070` | `8008D028` | 288 | MatrixNormal_2 | GEO_03_LIBGTE_3_7.OBJ:MatrixNormal_2 | PSY-Q 3.7 |
| `8008D190` | `8008D148` | 212 | catan | COR_06_LIBGTE_3_7.OBJ:catan | PSY-Q 3.7 |
| `8008D264` | `8008D21C` | 8 | (+0xd4 within catan) | MSC00_LIBGTE_4_0.OBJ | PSY-Q 4.0 |
| `8008D26C` | `8008D224` | 136 | InitGeom | MSC00_LIBGTE_3_6.OBJ:InitGeom | PSY-Q 3.6 |
| `8008D2F4` | `8008D2AC` | 144 | SquareRoot0 | MSC01_LIBGTE_3_5.OBJ:SquareRoot0 | PSY-Q 3.5 |
| `8008D384` | `8008D33C` | 140 | InvSquareRoot | MSC.OBJ:InvSquareRoot | stock(all versions identical) |
| `8008D410` | `8008D3C8` | 20 | VectorNormalS | MSC02_LIBGTE_3_3.OBJ:VectorNormalS | PSY-Q 3.3 |
| `8008D424` | `8008D3DC` | 44 | VectorNormal | MSC02_LIBGTE_3_3.OBJ:VectorNormal | PSY-Q 3.3 |
| `8008D450` | `8008D408` | 236 | VectorNormalSS | MSC02_LIBGTE_3_3.OBJ:VectorNormalSS | PSY-Q 3.3 |
| `8008D53C` | `8008D4F4` | 232 | MatrixNormal | MSC02_LIBGTE_3_3.OBJ:MatrixNormal | PSY-Q 3.3 |
| `8008D624` | `8008D5DC` | 160 | SquareRoot12 | MSC09_LIBGTE_3_5.OBJ:SquareRoot12 | PSY-Q 3.5 |
| `8008D6C4` | `8008D67C` | 272 | MulMatrix0 | MTX_000_LIBGTE_3_6.OBJ:MulMatrix0 | PSY-Q 3.6 |
| `8008D7D4` | `8008D78C` | 352 | ApplyMatrixLV | MTX_00.OBJ:ApplyMatrixLV | stock(all versions identical) |
| `8008D934` | `8008D8EC` | 272 | MulMatrix | MTX_03_LIBGTE_3_5.OBJ:MulMatrix | PSY-Q 3.5 |
| `8008DA44` | `8008D9FC` | 272 | MulMatrix2 | MTX_04_LIBGTE_3_5.OBJ:MulMatrix2 | PSY-Q 3.5 |
| `8008DB54` | `8008DB0C` | 80 | ApplyMatrix | MTX_05_LIBGTE_3_5.OBJ:ApplyMatrix | PSY-Q 3.5 |
| `8008DBA4` | `8008DB5C` | 96 | ApplyMatrixSV | MTX_06_LIBGTE_3_5.OBJ:ApplyMatrixSV | PSY-Q 3.5 |
| `8008DC04` | `8008DBBC` | 304 | ScaleMatrix | MTX_08_LIBGTE_3_5.OBJ:ScaleMatrix | PSY-Q 3.5 |
| `8008DD34` | `8008DCEC` | 48 | SetRotMatrix | GTE_FUN.OBJ:SetRotMatrix | stock(all versions identical) |
| `8008DD64` | `8008DD1C` | 48 | SetLightMatrix | GTE_FUN.OBJ:SetLightMatrix | stock(all versions identical) |
| `8008DD94` | `8008DD4C` | 48 | SetColorMatrix | GTE_FUN.OBJ:SetColorMatrix | stock(all versions identical) |
| `8008DDC4` | `8008DD7C` | 32 | SetTransMatrix | GTE_FUN.OBJ:SetTransMatrix | stock(all versions identical) |
| `8008DDE4` | `8008DD9C` | 32 | SetBackColor | GTE_FUN.OBJ:SetBackColor | stock(all versions identical) |
| `8008DE04` | `8008DDBC` | 32 | SetGeomOffset | REG12_LIBGTE_3_5.OBJ:SetGeomOffset | PSY-Q 3.5 |
| `8008DE24` | `8008DDDC` | 16 | SetGeomScreen | REG13_LIBGTE_3_5.OBJ:SetGeomScreen | PSY-Q 3.5 |
| `8008DE34` | `8008DDEC` | 40 | LightColor | SMP_00_LIBGTE_3_3.OBJ:LightColor | PSY-Q 3.3 |
| `8008DE5C` | `8008DE14` | 40 | DpqColorLight | SMP_00_LIBGTE_3_3.OBJ:DpqColorLight | PSY-Q 3.3 |
| `8008DE84` | `8008DE3C` | 60 | DpqColor3 | SMP_00_LIBGTE_3_3.OBJ:DpqColor3 | PSY-Q 3.3 |
| `8008DEC0` | `8008DE78` | 36 | Intpl | SMP_00_LIBGTE_3_3.OBJ:Intpl | PSY-Q 3.3 |
| `8008DEE4` | `8008DE9C` | 40 | Square12 | SMP_00_LIBGTE_3_3.OBJ:Square12 | PSY-Q 3.3 |
| `8008DF0C` | `8008DEC4` | 40 | Square0 | SMP_00_LIBGTE_3_3.OBJ:Square0 | PSY-Q 3.3 |
| `8008DF34` | `8008DEEC` | 32 | AverageZ3 | SMP_00_7.OBJ:AverageZ3 | stock(all versions identical) |
| `8008DF54` | `8008DF0C` | 36 | AverageZ4 | SMP_00_LIBGTE_3_3.OBJ:AverageZ4 | PSY-Q 3.3 |
| `8008DF78` | `8008DF30` | 88 | OuterProduct12 | SMP_00_LIBGTE_3_3.OBJ:OuterProduct12 | PSY-Q 3.3 |
| `8008DFD0` | `8008DF88` | 88 | OuterProduct0 | SMP_00_LIBGTE_3_3.OBJ:OuterProduct0 | PSY-Q 3.3 |
| `8008E028` | `8008DFE0` | 28 | Lzc | SMP_00_LIBGTE_3_3.OBJ:Lzc | PSY-Q 3.3 |
| `8008E044` | `8008DFFC` | 48 | RotTransPers | SMP_02_LIBGTE_3_5.OBJ:RotTransPers | PSY-Q 3.5 |
| `8008E074` | `8008E02C` | 96 | RotTransPers3 | SMP_03_LIBGTE_3_5.OBJ:RotTransPers3 | PSY-Q 3.5 |
| `8008E0D4` | `8008E08C` | 96 | RotAverage3 | CMB_01_LIBGTE_3_3.OBJ:RotAverage3 | PSY-Q 3.3 |
| `8008E134` | `8008E0EC` | 128 | RotAverage4 | CMB_02_LIBGTE_3_3.OBJ:RotAverage4 | PSY-Q 3.3 |
| `8008E1B4` | `8008E16C` | 64 | TransposeMatrix | FGO_00_LIBGTE_4_0.OBJ:TransposeMatrix | PSY-Q 4.0 |
| `8008E1F4` | `8008E1AC` | 656 | RotMatrix | FGO_01_LIBGTE_3_3.OBJ:RotMatrix | PSY-Q 3.3 |
| `8008E484` | `8008E43C` | 656 | RotMatrixYXZ | FGO_02_LIBGTE_3_3.OBJ:RotMatrixYXZ | PSY-Q 3.3 |
| `8008E714` | `8008E6CC` | 416 | RotMatrixX | FGO_04_LIBGTE_3_3.OBJ:RotMatrixX | PSY-Q 3.3 |
| `8008E8B4` | `8008E86C` | 416 | RotMatrixY | FGO_05_LIBGTE_3_3.OBJ:RotMatrixY | PSY-Q 3.3 |
| `8008EA54` | `8008EA0C` | 416 | RotMatrixZ | FGO_06_LIBGTE_3_3.OBJ:RotMatrixZ | PSY-Q 3.3 |
| `8008EBF4` | `8008EBAC` | 472 | DivideGT3 | DVGT3_04_LIBGTE_3_3.OBJ:DivideGT3 | PSY-Q 3.3 |
| `8008EDCC` | `8008ED84` | 32 | ReadSZfifo3 | REG04_LIBGTE_3_5.OBJ:ReadSZfifo3 | PSY-Q 3.5 |
| `8008EDEC` | `8008EDA4` | 144 | RotAverageNclip3 | CMB_06_LIBGTE_3_3.OBJ:RotAverageNclip3 | PSY-Q 3.3 |
| `8008EE7C` | `8008EE34` | 8 | RCpolyGT3 | DIVGT3A_LIBGTE_2_6.OBJ:RCpolyGT3 | PSY-Q 2.6 |
| `8008EE84` | `8008EE3C` | 1176 | RCpolyGT3A | DIVGT3A_LIBGTE_2_6.OBJ:RCpolyGT3A | PSY-Q 2.6 |
| `8008F31C` | `8008F2D4` | 384 | ratan2 | RATAN_LIBGTE_3_7.OBJ:ratan2 | PSY-Q 3.7 |
| `8008F49C` | `8008F454` | 160 | _patch_gte | PATCHGTE_LIBGTE_3_3.OBJ:_patch_gte | PSY-Q 3.3 |
| `8008F53C` | `8008F4F4` | 236 | LoadTPage | EXT_LIBGPU_3_7.OBJ:LoadTPage | PSY-Q 3.7 |
| `8008F628` | `8008F5E0` | 104 | LoadClut | EXT_LIBGPU_3_7.OBJ:LoadClut | PSY-Q 3.7 |
| `8008F690` | `8008F648` | 104 | LoadClut2 | EXT_LIBGPU_3_7.OBJ:LoadClut2 | PSY-Q 3.7 |
| `8008F6F8` | `8008F6B0` | 184 | SetDefDrawEnv | EXT_LIBGPU_4_0.OBJ:SetDefDrawEnv | PSY-Q 4.0 |
| `8008F7B0` | `8008F768` | 60 | SetDefDispEnv | EXT_BS_4_0_Ver_2.OBJ:SetDefDispEnv | stock(unknown ver) |
| `8008F7EC` | `8008F7A4` | 60 | GetTPage | PRIM_LIBGPU_4_0.OBJ:GetTPage | PSY-Q 4.0 |
| `8008F828` | `8008F7E0` | 24 | GetClut | PRIM_LIBGPU_2_6.OBJ:GetClut | PSY-Q 2.6 |
| `8008F840` | `8008F7F8` | 96 | DumpTPage | PRIM_LIBGPU_4_0.OBJ:DumpTPage | PSY-Q 4.0 |
| `8008F8A0` | `8008F858` | 64 | DumpClut | P03.OBJ:DumpClut | stock(all versions identical) |
| `8008F8E0` | `8008F898` | 28 | NextPrim | PRIM_LIBGPU_3_3.OBJ:NextPrim | PSY-Q 3.3 |
| `8008F8FC` | `8008F8B4` | 28 | IsEndPrim | PRIM_LIBGPU_3_3.OBJ:IsEndPrim | PSY-Q 3.3 |
| `8008F918` | `8008F8D0` | 60 | AddPrim | PRIM_LIBGPU_3_3.OBJ:AddPrim | PSY-Q 3.3 |
| `8008F954` | `8008F90C` | 60 | AddPrims | PRIM_LIBGPU_3_3.OBJ:AddPrims | PSY-Q 3.3 |
| `8008F990` | `8008F948` | 36 | CatPrim | PRIM_LIBGPU_3_3.OBJ:CatPrim | PSY-Q 3.3 |
| `8008F9B4` | `8008F96C` | 24 | TermPrim | PRIM_LIBGPU_3_3.OBJ:TermPrim | PSY-Q 3.3 |
| `8008F9CC` | `8008F984` | 40 | SetSemiTrans | PRIM_LIBGPU_2_6.OBJ:SetSemiTrans | PSY-Q 2.6 |
| `8008F9F4` | `8008F9AC` | 40 | SetShadeTex | PRIM_LIBGPU_2_6.OBJ:SetShadeTex | PSY-Q 2.6 |
| `8008FA1C` | `8008F9D4` | 20 | SetPolyF3 | PRIM_LIBGPU_3_7.OBJ:SetPolyF3 | PSY-Q 3.7 |
| `8008FA30` | `8008F9E8` | 20 | SetPolyFT3 | PRIM_LIBGPU_3_7.OBJ:SetPolyFT3 | PSY-Q 3.7 |
| `8008FA44` | `8008F9FC` | 20 | SetPolyG3 | PRIM_LIBGPU_3_7.OBJ:SetPolyG3 | PSY-Q 3.7 |
| `8008FA58` | `8008FA10` | 20 | SetPolyGT3 | PRIM_LIBGPU_3_7.OBJ:SetPolyGT3 | PSY-Q 3.7 |
| `8008FA6C` | `8008FA24` | 20 | SetPolyF4 | PRIM_LIBGPU_3_7.OBJ:SetPolyF4 | PSY-Q 3.7 |
| `8008FA80` | `8008FA38` | 20 | SetPolyFT4 | PRIM_LIBGPU_3_7.OBJ:SetPolyFT4 | PSY-Q 3.7 |
| `8008FA94` | `8008FA4C` | 20 | SetPolyG4 | PRIM_LIBGPU_3_7.OBJ:SetPolyG4 | PSY-Q 3.7 |
| `8008FAA8` | `8008FA60` | 20 | SetPolyGT4 | PRIM_LIBGPU_3_7.OBJ:SetPolyGT4 | PSY-Q 3.7 |
| `8008FABC` | `8008FA74` | 20 | SetSprt8 | PRIM_LIBGPU_3_7.OBJ:SetSprt8 | PSY-Q 3.7 |
| `8008FAD0` | `8008FA88` | 20 | SetSprt16 | PRIM_LIBGPU_3_7.OBJ:SetSprt16 | PSY-Q 3.7 |
| `8008FAE4` | `8008FA9C` | 20 | SetSprt | PRIM_LIBGPU_3_7.OBJ:SetSprt | PSY-Q 3.7 |
| `8008FAF8` | `8008FAB0` | 20 | SetTile1 | PRIM_LIBGPU_3_7.OBJ:SetTile1 | PSY-Q 3.7 |
| `8008FB0C` | `8008FAC4` | 20 | SetTile8 | PRIM_LIBGPU_3_7.OBJ:SetTile8 | PSY-Q 3.7 |
| `8008FB20` | `8008FAD8` | 20 | SetTile16 | PRIM_LIBGPU_3_7.OBJ:SetTile16 | PSY-Q 3.7 |
| `8008FB34` | `8008FAEC` | 20 | SetTile | PRIM_LIBGPU_3_7.OBJ:SetTile | PSY-Q 3.7 |
| `8008FB48` | `8008FB00` | 20 | SetLineF2 | PRIM_LIBGPU_3_7.OBJ:SetLineF2 | PSY-Q 3.7 |
| `8008FB5C` | `8008FB14` | 20 | SetLineG2 | PRIM_LIBGPU_3_7.OBJ:SetLineG2 | PSY-Q 3.7 |
| `8008FB70` | `8008FB28` | 32 | SetLineF3 | P29.OBJ:SetLineF3 | stock(all versions identical) |
| `8008FB90` | `8008FB48` | 32 | SetLineG3 | PRIM_LIBGPU_3_7.OBJ:SetLineG3 | PSY-Q 3.7 |
| `8008FBB0` | `8008FB68` | 32 | SetLineF4 | P31.OBJ:SetLineF4 | stock(all versions identical) |
| `8008FBD0` | `8008FB88` | 32 | SetLineG4 | PRIM_LIBGPU_3_7.OBJ:SetLineG4 | PSY-Q 3.7 |
| `8008FBF0` | `8008FBA8` | 44 | SetDrawTPage | PRIM_LIBGPU_4_0.OBJ:SetDrawTPage | PSY-Q 4.0 |
| `8008FC1C` | `8008FBD4` | 96 | SetDrawMove | P34.OBJ:SetDrawMove | stock(all versions identical) |
| `8008FC7C` | `8008FC34` | 108 | SetDrawLoad | PRIM_LIBGPU_3_7.OBJ:SetDrawLoad | PSY-Q 3.7 |
| `8008FCE8` | `8008FCA0` | 56 | MargePrim | PRIM_LIBGPU_3_6.OBJ:MargePrim | PSY-Q 3.6 |
| `8008FD20` | `8008FCD8` | 276 | DumpDrawEnv | PRIM_LIBGPU_4_0.OBJ:DumpDrawEnv | PSY-Q 4.0 |
| `8008FE34` | `8008FDEC` | 172 | DumpDispEnv | PRIM_LIBGPU_3_3.OBJ:DumpDispEnv | PSY-Q 3.3 |
| `8008FEE0` | `8008FE98` | 388 | ResetGraph | SYS_LIBGPU_3_7.OBJ:ResetGraph | PSY-Q 3.7 |
| `80090064` | `8009001C` | 276 | SetGraphReverse | SYS_LIBGPU_3_7.OBJ:SetGraphReverse | PSY-Q 3.7 |
| `80090178` | `80090130` | 100 | SetGraphDebug | SYS_LIBGPU_3_7.OBJ:SetGraphDebug | PSY-Q 3.7 |
| `800901DC` | `80090194` | 172 | SetGraphQueue | SYS_LIBGPU_3_7.OBJ:SetGraphQueue | PSY-Q 3.7 |
| `80090288` | `80090240` | 16 | GetGraphType | SYS_LIBGPU_2_6.OBJ:GetGraphType | PSY-Q 2.6 |
| `80090298` | `80090250` | 16 | GetGraphDebug | SYS_LIBGPU_2_6.OBJ:GetGraphDebug | PSY-Q 2.6 |
| `800902A8` | `80090260` | 92 | DrawSyncCallback | SYS_LIBGPU_3_3.OBJ:DrawSyncCallback | PSY-Q 3.3 |
| `80090304` | `800902BC` | 156 | SetDispMask | SYS_LIBGPU_3_7.OBJ:SetDispMask | PSY-Q 3.7 |
| `800903A0` | `80090358` | 108 | DrawSync | SYS_LIBGPU_3_3.OBJ:DrawSync | PSY-Q 3.3 |
| `8009040C` | `800903C4` | 296 | checkRECT | SYS_LIBGPU_3_7.OBJ:checkRECT | PSY-Q 3.7 |
| `80090534` | `800904EC` | 148 | ClearImage | SYS_LIBGPU_3_7.OBJ:ClearImage | PSY-Q 3.7 |
| `800905C8` | `80090580` | 156 | ClearImage2 | SYS_LIBGPU_3_7.OBJ:ClearImage2 | PSY-Q 3.7 |
| `80090664` | `8009061C` | 100 | LoadImage | SYS_LIBGPU_3_7.OBJ:LoadImage | PSY-Q 3.7 |
| `800906C8` | `80090680` | 100 | StoreImage | SYS_LIBGPU_3_7.OBJ:StoreImage | PSY-Q 3.7 |
| `8009072C` | `800906E4` | 196 | MoveImage | SYS_LIBGPU_3_7.OBJ:MoveImage | PSY-Q 3.7 |
| `800907F0` | `800907A8` | 184 | ClearOTag | SYS_LIBGPU_3_3.OBJ:ClearOTag | PSY-Q 3.3 |
| `800908A8` | `80090860` | 152 | ClearOTagR | SYS_LIBGPU_3_3.OBJ:ClearOTagR | PSY-Q 3.3 |
| `80090940` | `800908F8` | 96 | DrawPrim | SYS_LIBGPU_3_3.OBJ:DrawPrim | PSY-Q 3.3 |
| `800909A0` | `80090958` | 116 | DrawOTag | SYS_LIBGPU_3_3.OBJ:DrawOTag | PSY-Q 3.3 |
| `80090A14` | `800909CC` | 260 | PutDrawEnv | SYS_LIBGPU_3_7.OBJ:PutDrawEnv | PSY-Q 3.7 |
| `80090B18` | `80090AD0` | 284 | DrawOTagEnv | SYS_LIBGPU_3_7.OBJ:DrawOTagEnv | PSY-Q 3.7 |
| `80090C34` | `80090BEC` | 56 | GetDrawEnv | SYS_LIBGPU_3_7.OBJ:GetDrawEnv | PSY-Q 3.7 |
| `80090C6C` | `80090C24` | 1192 | PutDispEnv | SYS_LIBGPU_3_7.OBJ:PutDispEnv | PSY-Q 3.7 |
| `80091114` | `800910CC` | 56 | GetDispEnv | SYS_LIBGPU_3_7.OBJ:GetDispEnv | PSY-Q 3.7 |
| `8009114C` | `80091104` | 48 | GetODE | SYS_LIBGPU_3_7.OBJ:GetODE | PSY-Q 3.7 |
| `8009117C` | `80091134` | 60 | SetTexWindow | SYS_LIBGPU_3_7.OBJ:SetTexWindow | PSY-Q 3.7 |
| `800911B8` | `80091170` | 132 | SetDrawArea | SYS_LIBGPU_3_7.OBJ:SetDrawArea | PSY-Q 3.7 |
| `8009123C` | `800911F4` | 68 | SetDrawOffset | SYS_LIBGPU_3_7.OBJ:SetDrawOffset | PSY-Q 3.7 |
| `80091280` | `80091238` | 44 | SetPriority | SYS_LIBGPU_3_7.OBJ:SetPriority | PSY-Q 3.7 |
| `800912AC` | `80091264` | 88 | SetDrawMode | SYS_LIBGPU_3_7.OBJ:SetDrawMode | PSY-Q 3.7 |
| `80091304` | `800912BC` | 536 | SetDrawEnv | SYS_LIBGPU_3_7.OBJ:SetDrawEnv | PSY-Q 3.7 |
| `8009151C` | `800914D4` | 656 | SetDrawEnv2 | SYS_LIBGPU_3_7.OBJ:SetDrawEnv2 | PSY-Q 3.7 |
| `800917AC` | `80091764` | 88 | get_mode | SYS_LIBGPU_3_7.OBJ:get_mode | PSY-Q 3.7 |
| `80091804` | `800917BC` | 204 | get_cs | SYS_LIBGPU_3_7.OBJ:get_cs | PSY-Q 3.7 |
| `800918D0` | `80091888` | 204 | get_ce | SYS_LIBGPU_3_7.OBJ:get_ce | PSY-Q 3.7 |
| `8009199C` | `80091954` | 68 | get_ofs | SYS_LIBGPU_3_7.OBJ:get_ofs | PSY-Q 3.7 |
| `800919E0` | `80091998` | 132 | get_tw | GPUSYS.OBJ:get_tw | stock(all versions identical) |
| `80091A64` | `80091A1C` | 176 | get_dx | SYS_LIBGPU_3_7.OBJ:get_dx | PSY-Q 3.7 |
| `80091B14` | `80091ACC` | 24 | GPU_clearque | GPUSYS.OBJ:GPU_clearque | stock(all versions identical) |
| `80091B2C` | `80091AE4` | 232 | _otc | SYS_LIBGPU_3_3.OBJ:_otc | PSY-Q 3.3 |
| `80091C14` | `80091BCC` | 604 | _clr | SYS_LIBGPU_3_7.OBJ:_clr | PSY-Q 3.7 |
| `80091E70` | `80091E28` | 572 | _dws | SYS_LIBGPU_3_7.OBJ:_dws | PSY-Q 3.7 |
| `800920AC` | `80092064` | 644 | _drs | SYS_LIBGPU_3_7.OBJ:_drs | PSY-Q 3.7 |
| `80092330` | `800922E8` | 40 | _ctl | SYS_LIBGPU_3_5.OBJ:_ctl | PSY-Q 3.5 |
| `80092358` | `80092310` | 20 | _getctl | SYS_LIBGPU_3_5.OBJ:_getctl | PSY-Q 3.5 |
| `8009236C` | `80092324` | 80 | _cwb | SYS_LIBGPU_3_3.OBJ:_cwb | PSY-Q 3.3 |
| `800923BC` | `80092374` | 76 | _cwc | SYS_LIBGPU_3_3.OBJ:_cwc | PSY-Q 3.3 |
| `80092408` | `800923C0` | 48 | _param | SYS_LIBGPU_3_3.OBJ:_param | PSY-Q 3.3 |
| `80092438` | `800923F0` | 36 | siocons | SIOHANDL_LIBSIO_3_6.OBJ:siocons | PSY-Q 3.6 |
| `8009245C` | `80092414` | 736 | _addque2 | SYS_LIBGPU_3_7.OBJ:_addque2 | PSY-Q 3.7 |
| `8009273C` | `800926F4` | 748 | _exeque | SYS_LIBGPU_3_7.OBJ:_exeque | PSY-Q 3.7 |
| `80092A28` | `800929E0` | 348 | _reset | SYS_LIBGPU_3_7.OBJ:_reset | PSY-Q 3.7 |
| `80092B84` | `80092B3C` | 328 | _sync | SYS_LIBGPU_3_7.OBJ:_sync | PSY-Q 3.7 |
| `80092CCC` | `80092C84` | 52 | set_alarm | SYS_LIBGPU_3_3.OBJ:set_alarm | PSY-Q 3.3 |
| `80092D00` | `80092CB8` | 348 | (+0x19fc within SetDrawEnv) | UNRESOLVED | - |
| `80092E5C` | `80092E14` | 16 | CD_set_test_parmnum | BIOS_LIBCD_2_6.OBJ:CD_set_test_parmnum | PSY-Q 2.6 |
| `80092E6C` | `80092E24` | 220 | _version | SYS_LIBGPU_3_7.OBJ:_version | PSY-Q 3.7 |
| `80092F48` | `80092F00` | 44 | memset | GPUSYS.OBJ:memset | stock(all versions identical) |
| `80092F74` | `80092F2C` | 16 | OpenTIM | T00.OBJ:OpenTIM | stock(all versions identical) |
| `80092F84` | `80092F3C` | 104 | ReadTIM | TMD_LIBGPU_3_7.OBJ:ReadTIM | PSY-Q 3.7 |
| `80092FEC` | `80092FA4` | 64 | OpenTMD | T01.OBJ:OpenTMD | stock(all versions identical) |
| `8009302C` | `80092FE4` | 684 | ReadTMD | TMD_LIBGPU_3_7.OBJ:ReadTMD | PSY-Q 3.7 |
| `800932D8` | `80093290` | 288 | get_tim_addr | TMD_LIBGPU_3_7.OBJ:get_tim_addr | PSY-Q 3.7 |
| `800933F8` | `800933B0` | 408 | get_tmd_addr | TMD_LIBGPU_3_7.OBJ:get_tmd_addr | PSY-Q 3.7 |
| `80093590` | `80093548` | 4832 | unpack_packet | TMD_LIBGPU_4_0.OBJ:unpack_packet | PSY-Q 4.0 |
| `80094870` | `80094828` | 56 | DecDCTReset | LIBPRESS_LIBPRESS_3_3.OBJ:DecDCTReset | PSY-Q 3.3 |
| `800948A8` | `80094860` | 140 | DecDCTGetEnv | LIBPRESS_LIBPRESS_3_7.OBJ:DecDCTGetEnv | PSY-Q 3.7 |
| `80094934` | `800948EC` | 156 | DecDCTPutEnv | LIBPRESS_LIBPRESS_3_7.OBJ:DecDCTPutEnv | PSY-Q 3.7 |
| `800949D0` | `80094988` | 12 | DecDCTBufSize | LIBPRESS_LIBPRESS_2_6.OBJ:DecDCTBufSize | PSY-Q 2.6 |
| `800949DC` | `80094994` | 124 | DecDCTin | LIBPRESS_LIBPRESS_3_3.OBJ:DecDCTin | PSY-Q 3.3 |
| `80094A58` | `80094A10` | 32 | DecDCTout | LIBPRESS_LIBPRESS_3_3.OBJ:DecDCTout | PSY-Q 3.3 |
| `80094A78` | `80094A30` | 60 | DecDCTinSync | LIBPRESS_LIBPRESS_3_6.OBJ:DecDCTinSync | PSY-Q 3.6 |
| `80094AB4` | `80094A6C` | 60 | DecDCToutSync | LIBPRESS_LIBPRESS_3_6.OBJ:DecDCToutSync | PSY-Q 3.6 |
| `80094AF0` | `80094AA8` | 36 | DecDCTinCallback | LIBPRESS_LIBPRESS_3_3.OBJ:DecDCTinCallback | PSY-Q 3.3 |
| `80094B14` | `80094ACC` | 36 | DecDCToutCallback | LIBPRESS_LIBPRESS_3_7.OBJ:DecDCToutCallback | PSY-Q 3.7 |
| `80094B38` | `80094AF0` | 252 | MDEC_reset | LIBPRESS_LIBPRESS_3_7.OBJ:MDEC_reset | PSY-Q 3.7 |
| `80094C34` | `80094BEC` | 148 | MDEC_in | LIBPRESS_LIBPRESS_3_3.OBJ:MDEC_in | PSY-Q 3.3 |
| `80094CC8` | `80094C80` | 144 | MDEC_out | LIBPRESS_LIBPRESS_3_3.OBJ:MDEC_out | PSY-Q 3.3 |
| `80094D58` | `80094D10` | 152 | MDEC_in_sync | LIBPRESS_LIBPRESS_3_4.OBJ:MDEC_in_sync | PSY-Q 3.4 |
| `80094DF0` | `80094DA8` | 152 | MDEC_in_sync | LIBPRESS_LIBPRESS_3_3.OBJ:MDEC_in_sync | PSY-Q 3.3 |
| `80094E88` | `80094E40` | 24 | GPU_clearque | GPUSYS.OBJ:GPU_clearque | stock(all versions identical) |
| `80094EA0` | `80094E58` | 304 | timeout | LIBPRESS_LIBPRESS_3_5.OBJ:timeout | PSY-Q 3.5 |
| `80094FD0` | `80094F88` | 4 | (+0x4bc within DecDCToutCallback) | VLC_C_LIBPRESS_3_7.OBJ | PSY-Q 3.7 |
| `80094FD4` | `80094F8C` | 48 | DecDCTvlcSize | VLC_LIBPRESS_3_5.OBJ:DecDCTvlcSize | PSY-Q 3.5 |
| `80095004` | `80094FBC` | 868 | DecDCTvlc | VLC_LIBPRESS_3_6.OBJ:DecDCTvlc | PSY-Q 3.6 |
| `80095368` | `80095320` | 16 | _bu_init | C112_LIBAPI_2_6.OBJ:_bu_init | PSY-Q 2.6 |
| `80095378` | `80095330` | 84 | InitCARD | INIT_LIBCARD_3_6.OBJ:InitCARD | PSY-Q 3.6 |
| `800953CC` | `80095384` | 56 | StartCARD | INIT_LIBCARD_3_6.OBJ:StartCARD | PSY-Q 3.6 |
| `80095404` | `800953BC` | 48 | StopCARD | INIT_LIBCARD_3_6.OBJ:StopCARD | PSY-Q 3.6 |
| `80095434` | `800953EC` | 16 | InitCARD2 | A74_LIBCARD_3_6.OBJ:InitCARD2 | PSY-Q 3.6 |
| `80095444` | `800953FC` | 16 | StartCARD2 | A75_LIBCARD_3_6.OBJ:StartCARD2 | PSY-Q 3.6 |
| `80095454` | `8009540C` | 16 | StopCARD2 | A76_LIBCARD_3_6.OBJ:StopCARD2 | PSY-Q 3.6 |
| `80095464` | `8009541C` | 128 | _ExitCard | END_LIBCARD_3_6.OBJ:_ExitCard | PSY-Q 3.6 |
| `800954E4` | `8009549C` | 88 | (+0x80 within _ExitCard) | PATCH_LIBCARD_3_6.OBJ | PSY-Q 3.6 |
| `8009553C` | `800954F4` | 184 | _patch_card | PATCH_LIBCARD_3_6.OBJ:_patch_card | PSY-Q 3.6 |
| `800955F4` | `800955AC` | 144 | _patch_card2 | PATCH_LIBCARD_3_6.OBJ:_patch_card2 | PSY-Q 3.6 |
| `80095684` | `8009563C` | 16 | InitHeap | C57_LIBAPI_2_6.OBJ:InitHeap | PSY-Q 2.6 |
| `80095694` | `8009564C` | 16 | FlushCache | C68_LIBAPI_2_6.OBJ:FlushCache | PSY-Q 2.6 |
| `800956A4` | `8009565C` | 16 | GPU_cw | C73_LIBAPI_2_6.OBJ:GPU_cw | PSY-Q 2.6 |
| `800956B4` | `8009566C` | 8 | (+0x10 within GPU_cw) | C114_LIBAPI_4_2.OBJ | PSY-Q 4.2 |
| `800956BC` | `80095674` | 24 | _96_remove | C114_LIBAPI_3_6.OBJ:_96_remove | PSY-Q 3.6 |
| `800956D4` | `8009568C` | 16 | DeliverEvent | A07_LIBAPI_2_6.OBJ:DeliverEvent | PSY-Q 2.6 |
| `800956E4` | `8009569C` | 16 | OpenEvent | A08_LIBAPI_2_6.OBJ:OpenEvent | PSY-Q 2.6 |
| `800956F4` | `800956AC` | 16 | CloseEvent | A09_LIBAPI_2_6.OBJ:CloseEvent | PSY-Q 2.6 |
| `80095704` | `800956BC` | 16 | WaitEvent | A10_LIBAPI_2_6.OBJ:WaitEvent | PSY-Q 2.6 |
| `80095714` | `800956CC` | 16 | TestEvent | A11_LIBAPI_2_6.OBJ:TestEvent | PSY-Q 2.6 |
| `80095724` | `800956DC` | 16 | EnableEvent | A12_LIBAPI_2_6.OBJ:EnableEvent | PSY-Q 2.6 |
| `80095734` | `800956EC` | 16 | DisableEvent | A13_LIBAPI_2_6.OBJ:DisableEvent | PSY-Q 2.6 |
| `80095744` | `800956FC` | 16 | OpenTh | A14_LIBAPI_2_6.OBJ:OpenTh | PSY-Q 2.6 |
| `80095754` | `8009570C` | 16 | CloseTh | A15_LIBAPI_2_6.OBJ:CloseTh | PSY-Q 2.6 |
| `80095764` | `8009571C` | 16 | ChangeTh | A16_LIBAPI_2_6.OBJ:ChangeTh | PSY-Q 2.6 |
| `80095774` | `8009572C` | 16 | ReturnFromException | A23_LIBAPI_2_6.OBJ:ReturnFromException | PSY-Q 2.6 |
| `80095784` | `8009573C` | 16 | ResetEntryInt | A24_LIBAPI_2_6.OBJ:ResetEntryInt | PSY-Q 2.6 |
| `80095794` | `8009574C` | 16 | HookEntryInt | A25_LIBAPI_2_6.OBJ:HookEntryInt | PSY-Q 2.6 |
| `800957A4` | `8009575C` | 16 | EnterCriticalSection | A36_LIBAPI_2_6.OBJ:EnterCriticalSection | PSY-Q 2.6 |
| `800957B4` | `8009576C` | 16 | ExitCriticalSection | A37_LIBAPI_2_6.OBJ:ExitCriticalSection | PSY-Q 2.6 |
| `800957C4` | `8009577C` | 16 | open | A50_LIBAPI_2_6.OBJ:open | PSY-Q 2.6 |
| `800957D4` | `8009578C` | 16 | lseek | A51_LIBAPI_2_6.OBJ:lseek | PSY-Q 2.6 |
| `800957E4` | `8009579C` | 16 | read | A52_LIBAPI_2_6.OBJ:read | PSY-Q 2.6 |
| `800957F4` | `800957AC` | 16 | write | A53_LIBAPI_2_6.OBJ:write | PSY-Q 2.6 |
| `80095804` | `800957BC` | 16 | close | A54_LIBAPI_2_6.OBJ:close | PSY-Q 2.6 |
| `80095814` | `800957CC` | 16 | format | A65_LIBAPI_2_6.OBJ:format | PSY-Q 2.6 |
| `80095824` | `800957DC` | 16 | nextfile | A67_LIBAPI_2_6.OBJ:nextfile | PSY-Q 2.6 |
| `80095834` | `800957EC` | 16 | ChangeClearPAD | A91_LIBAPI_2_6.OBJ:ChangeClearPAD | PSY-Q 2.6 |
| `80095844` | `800957FC` | 16 | GetGp | A94_LIBAPI_3_0.OBJ:GetGp | PSY-Q 3.0 |
| `80095854` | `8009580C` | 16 | ChangeClearRCnt | L10_LIBAPI_2_6.OBJ:ChangeClearRCnt | PSY-Q 2.6 |
| `80095864` | `8009581C` | 156 | SetRCnt | COUNTER_LIBAPI_3_7.OBJ:SetRCnt | PSY-Q 3.7 |
| `80095900` | `800958B8` | 56 | GetRCnt | COUNTER_LIBAPI_3_0.OBJ:GetRCnt | PSY-Q 3.0 |
| `80095938` | `800958F0` | 48 | StartRCnt | COUNTER_LIBAPI_4_1.OBJ:StartRCnt | PSY-Q 4.1 |
| `80095968` | `80095920` | 52 | StopRCnt | COUNTER_LIBAPI_4_1.OBJ:StopRCnt | PSY-Q 4.1 |
| `8009599C` | `80095954` | 56 | ResetRCnt | COUNTER_LIBAPI_3_3.OBJ:ResetRCnt | PSY-Q 3.3 |
| `800959D4` | `8009598C` | 672 | firstfile | FIRST.OBJ:firstfile | stock(all versions identical) |
| `80095C74` | `80095C2C` | 16 | firstfile2 | A66_LIBAPI_4_2.OBJ:firstfile2 | PSY-Q 4.2 |
| `80095C84` | `80095C3C` | 32 | PadChkVsync | PADENTRY_LIBPAD_4_2.OBJ:PadChkVsync | PSY-Q 4.2 |
| `80095CA4` | `80095C5C` | 32 | PadStartCom | PADENTRY_LIBPAD_4_2.OBJ:PadStartCom | PSY-Q 4.2 |
| `80095CC4` | `80095C7C` | 32 | PadStopCom | PADENTRY_LIBPAD_4_2.OBJ:PadStopCom | PSY-Q 4.2 |
| `80095CE4` | `80095C9C` | 76 | PadChkMtap | PADENTRY_LIBPAD_4_2.OBJ:PadChkMtap | PSY-Q 4.2 |
| `80095D30` | `80095CE8` | 192 | PadGetState | PADENTRY_LIBPAD_4_2.OBJ:PadGetState | PSY-Q 4.2 |
| `80095DF0` | `80095DA8` | 248 | PadInfoMode | PADENTRY_LIBPAD_4_2.OBJ:PadInfoMode | PSY-Q 4.2 |
| `80095EE8` | `80095EA0` | 212 | PadInfoAct | PADENTRY_LIBPAD_4_2.OBJ:PadInfoAct | PSY-Q 4.2 |
| `80095FBC` | `80095F74` | 168 | PadInfoComb | PADENTRY_LIBPAD_4_2.OBJ:PadInfoComb | PSY-Q 4.2 |
| `80096064` | `8009601C` | 56 | PadSetActAlign | PADENTRY_LIBPAD_4_2.OBJ:PadSetActAlign | PSY-Q 4.2 |
| `8009609C` | `80096054` | 72 | PadSetMainMode | PADENTRY_LIBPAD_4_2.OBJ:PadSetMainMode | PSY-Q 4.2 |
| `800960E4` | `8009609C` | 80 | PadSetAct | PADENTRY_LIBPAD_4_2.OBJ:PadSetAct | PSY-Q 4.2 |
| `80096134` | `800960EC` | 280 | PadEnableCom | PADMAIN_LIBPAD_4_2.OBJ:PadEnableCom | PSY-Q 4.2 |
| `8009624C` | `80096204` | 512 | _padSetVsyncParam | PADMAIN_LIBPAD_4_2.OBJ:_padSetVsyncParam | PSY-Q 4.2 |
| `8009644C` | `80096404` | 20 | _padChkVsync | PADMAIN_LIBPAD_4_2.OBJ:_padChkVsync | PSY-Q 4.2 |
| `80096460` | `80096418` | 204 | _padStartCom | PADMAIN_LIBPAD_4_2.OBJ:_padStartCom | PSY-Q 4.2 |
| `8009652C` | `800964E4` | 68 | _padStopCom | PADMAIN_LIBPAD_4_2.OBJ:_padStopCom | PSY-Q 4.2 |
| `80096570` | `80096528` | 732 | _padInitSioMode | PADMAIN_LIBPAD_4_2.OBJ:_padInitSioMode | PSY-Q 4.2 |
| `8009684C` | `80096804` | 472 | _padSioRW | PADMAIN_LIBPAD_4_3.OBJ:_padSioRW | PSY-Q 4.3 |
| `80096A24` | `800969DC` | 564 | _padSioRW2 | LIBPAD.LIB:PADMAIN:_padSioRW2 | custom-built (tools/custom-sdk) |
| `80096C58` | `80096C10` | 144 | _padClrIntSio0 | PADMAIN_LIBPAD_4_2.OBJ:_padClrIntSio0 | PSY-Q 4.2 |
| `80096CE8` | `80096CA0` | 44 | _padWaitRXready | LIBPAD.LIB:PADMAIN:_padWaitRXready | custom-built (tools/custom-sdk) |
| `80096D14` | `80096CCC` | 16 | SysEnqIntRP | L02_COMB_2_6.OBJ:SysEnqIntRP | PSY-Q 2.6 |
| `80096D24` | `80096CDC` | 16 | SysDeqIntRP | L03_LIBAPI_2_6.OBJ:SysDeqIntRP | PSY-Q 2.6 |
| `80096D34` | `80096CEC` | 12 | _padSetAct | PADCMD_LIBPAD_4_2.OBJ:_padSetAct | PSY-Q 4.2 |
| `80096D40` | `80096CF8` | 16 | _padSetCmd | PADCMD_LIBPAD_4_2.OBJ:_padSetCmd | PSY-Q 4.2 |
| `80096D50` | `80096D08` | 132 | _padSendAtLoadInfo | PADCMD_LIBPAD_4_2.OBJ:_padSendAtLoadInfo | PSY-Q 4.2 |
| `80096DD4` | `80096D8C` | 332 | _padRecvAtLoadInfo | PADCMD_LIBPAD_4_2.OBJ:_padRecvAtLoadInfo | PSY-Q 4.2 |
| `80096F20` | `80096ED8` | 56 | _padGetActSize | PADCMD_LIBPAD_4_2.OBJ:_padGetActSize | PSY-Q 4.2 |
| `80096F58` | `80096F10` | 1008 | _padLoadActInfo | PADCMD_LIBPAD_4_2.OBJ:_padLoadActInfo | PSY-Q 4.2 |
| `80097348` | `80097300` | 332 | _padSetActAlign | PADCMD_LIBPAD_4_2.OBJ:_padSetActAlign | PSY-Q 4.2 |
| `80097494` | `8009744C` | 332 | _padSetMainMode | PADCMD_LIBPAD_4_2.OBJ:_padSetMainMode | PSY-Q 4.2 |
| `800975E0` | `80097598` | 180 | _padCmdParaMode | PADCMD_LIBPAD_4_2.OBJ:_padCmdParaMode | PSY-Q 4.2 |
| `80097694` | `8009764C` | 1504 | (+0xb4 within _padCmdParaMode) | LIBPAD.LIB:PADIF | custom-built (tools/custom-sdk) |
| `80097C74` | `80097C2C` | 1632 | PadInitDirect | PADPORTD_LIBPAD_4_2.OBJ:PadInitDirect | PSY-Q 4.2 |
| `800982D4` | `8009828C` | 876 | _padInitDirSeq | PADSEQD_LIBPAD_4_2.OBJ:_padInitDirSeq | PSY-Q 4.2 |
| `80098640` | `800985F8` | 276 | _dirFailAuto | PADSEQD_LIBPAD_4_2.OBJ:_dirFailAuto | PSY-Q 4.2 |
| `80098754` | `8009870C` | 32 | setRC2wait | WAITRC2_LIBPAD_4_3.OBJ:setRC2wait | PSY-Q 4.3 |
| `80098774` | `8009872C` | 160 | chkRC2wait | WAITRC2_LIBPAD_4_3.OBJ:chkRC2wait | PSY-Q 4.3 |
| `80098814` | `800987CC` | 8 | (+0xa0 within chkRC2wait) | A63_LIBC_4_0.OBJ | PSY-Q 4.0 |
| `8009881C` | `800987D4` | 24 | puts | A63_LIBC_3_6.OBJ:puts | PSY-Q 3.6 |
| `80098834` | `800987EC` | 16 | setjmp | C19_LIBAPI_2_6.OBJ:setjmp | PSY-Q 2.6 |
| `80098844` | `800987FC` | 16 | strcmp | C23_LIBAPI_2_6.OBJ:strcmp | PSY-Q 2.6 |
| `80098854` | `8009880C` | 16 | strcpy | C25_LIBAPI_2_6.OBJ:strcpy | PSY-Q 2.6 |
| `80098864` | `8009881C` | 16 | bzero | C40_LIBAPI_2_6.OBJ:bzero | PSY-Q 2.6 |
| `80098874` | `8009882C` | 16 | memcpy | C42_LIBAPI_2_6.OBJ:memcpy | PSY-Q 2.6 |
| `80098884` | `8009883C` | 16 | memset | C43_LIBAPI_2_6.OBJ:memset | PSY-Q 2.6 |
| `80098894` | `8009884C` | 16 | (unlabeled tail, within memset) | UNRESOLVED | - |
