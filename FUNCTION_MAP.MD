# bio2-ds .text Region Map

Every byte of the main EXE's `.text` section, mapped to its owning function or object and source, for all four builds. All paths are relative to the project root.

| Build | Make command | Executable | `.text` | Bytes | Game code ends / SDK starts |
|---|---|---|---|---|---|
| Disc 1 en-us | `make LOCALE=EN_US` | `SLUS_007.48` | `800128C4`-`800988A4` | 548832 | `80078400` |
| Disc 2 en-us | `make DISC=2 LOCALE=EN_US` | `SLUS_007.56` | `800128C4`-`8009885C` | 548760 | `800783B8` |
| Disc 1 ja-jp | `make LOCALE=JA_JP` | `SLPS_015.10` | `800128CC`-`80098AD4` | 549384 | `80078630` |
| Disc 2 ja-jp | `make DISC=2 LOCALE=JA_JP` | `SLPS_015.11` | `800128CC`-`80098B78` | 549548 | `800786D4` |

- Addresses come from each build's link map, except SDK static functions, which no map lists: their addresses in the other builds follow from the SDK region's constant shift. `-` means the build does not contain the function.
- Game code (below the SDK start): decompiled C/ASM source in `Bio2/prog`.
- SDK region (132260 bytes in every build): the same code in all four, only shifted. It is resolved to the specific stock PSY-Q library and version, a custom-built SDK piece, or hand-reconstructed source in `Bio2/lib` (`unknown/custom` in the Version column).
- Unresolved: 364 bytes of the SDK region, see Known gaps.

## Known gaps (unresolved residue)

No stock PSY-Q object (any of 15 archived versions, 2.0-4.6), custom archive or `Bio2/lib` source reproduces these spans.

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Length | Context |
|---|---|---|---|---|---|
| `80092D00` | `80092CB8` | `80092F30` | `80092FD4` | 348 | (+0x19fc within SetDrawEnv) |
| `80098894` | `8009884C` | `80098AC4` | `80098B68` | 16 | (unlabeled tail, within memset) |

## Game code

### Bio2/prog/CD.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `800128C4` | `800128C4` | `800128CC` | `800128CC` | Cd_init | Bio2/prog/CD.C | n/a |
| `80012984` | `80012984` | `8001298C` | `8001298C` | Cd_system_control | Bio2/prog/CD.C | n/a |
| `800129B4` | `800129B4` | `800129BC` | `800129BC` | Xa_play | Bio2/prog/CD.C | n/a |
| `80012C2C` | `80012C2C` | `80012C34` | `80012C34` | Xa_error | Bio2/prog/CD.C | n/a |
| `80012C68` | `80012C68` | `80012C70` | `80012C70` | Xa_control | Bio2/prog/CD.C | n/a |
| `80012CA4` | `80012CA4` | `80012CAC` | `80012CAC` | Xa_control_stop | Bio2/prog/CD.C | n/a |
| `80012CD8` | `80012CD8` | `80012CE0` | `80012CE0` | Xa_control_init | Bio2/prog/CD.C | n/a |
| `80012D30` | `80012D30` | `80012D38` | `80012D38` | Xa_seek | Bio2/prog/CD.C | n/a |
| `80012DC8` | `80012DC8` | `80012DD0` | `80012DD0` | Xa_ready_cb | Bio2/prog/CD.C | n/a |
| `80012E70` | `80012E70` | `80012E78` | `80012E78` | Xa_control_play | Bio2/prog/CD.C | n/a |
| `80012F48` | `80012F48` | `80012F50` | `80012F50` | Xa_control_end | Bio2/prog/CD.C | n/a |
| `80012FB8` | `80012FB8` | `80012FC0` | `80012FC0` | Cd_read | Bio2/prog/CD.C | n/a |
| `800132B0` | `800132B0` | `800132B8` | `800132B8` | Cd_read_s | Bio2/prog/CD.C | n/a |
| `80013714` | `80013714` | `80013678` | `80013678` | Cd_cdsync_cb | Bio2/prog/CD.C | n/a |
| `8001376C` | `8001376C` | `800136D0` | `800136D0` | Cd_ready_cb | Bio2/prog/CD.C | n/a |
| `80013A7C` | `80013A7C` | `800139E0` | `800139E0` | Cd_set_stereo | Bio2/prog/CD.C | n/a |
| `80013AC8` | `80013AC8` | `80013A2C` | `80013A2C` | Set_volume | Bio2/prog/CD.C | n/a |
| `80013B4C` | `80013B4C` | `80013AB0` | `80013AB0` | Change_volume | Bio2/prog/CD.C | n/a |

### Bio2/prog/DOOR.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80013BC4` | `80013BC4` | `80013B28` | `80013B28` | Door_main | Bio2/prog/DOOR.C | n/a |
| `80013C1C` | `80013C1C` | `80013B80` | `80013B80` | Door_init | Bio2/prog/DOOR.C | n/a |
| `80013EB4` | `80013EB4` | `80013E18` | `80013E18` | Door_move | Bio2/prog/DOOR.C | n/a |
| `80014058` | `80014058` | `80013F98` | `80013F98` | Door_scheduler_main | Bio2/prog/DOOR.C | n/a |
| `8001417C` | `8001417C` | `800140BC` | `800140BC` | Door_exit | Bio2/prog/DOOR.C | n/a |
| `8001468C` | `8001468C` | `800145CC` | `800145CC` | DoorSort | Bio2/prog/DOOR.C | n/a |
| `80014B40` | `80014B40` | `80014A80` | `80014A80` | Door_model_init | Bio2/prog/DOOR.C | n/a |
| `80014BA4` | `80014BA4` | `80014AE4` | `80014AE4` | Door_model_set | Bio2/prog/DOOR.C | n/a |
| `80014CD0` | `80014CD0` | `80014C10` | `80014C10` | Door_snd_trans | Bio2/prog/DOOR.C | n/a |
| `80015064` | `80015064` | `80014F98` | `80014F98` | Door_texture_load | Bio2/prog/DOOR.C | n/a |
| `80015128` | `80015128` | `8001505C` | `8001505C` | Bgm_unlock_ck | Bio2/prog/DOOR.C | n/a |

### Bio2/prog/EM_SUB.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80015280` | `80015280` | `800151B4` | `800151B4` | Hani_ck | Bio2/prog/EM_SUB.C | n/a |
| `800152C8` | `800152C8` | `800151FC` | `800151FC` | Add_speedXZ | Bio2/prog/EM_SUB.C | n/a |
| `80015350` | `80015350` | `80015284` | `80015284` | Add_speedXYZ | Bio2/prog/EM_SUB.C | n/a |
| `800153F4` | `800153F4` | `80015328` | `80015328` | Add_speedXYZsuper | Bio2/prog/EM_SUB.C | n/a |
| `800154AC` | `800154AC` | `800153E0` | `800153E0` | Direction_ck | Bio2/prog/EM_SUB.C | n/a |
| `80015558` | `80015558` | `8001548C` | `8001548C` | Goto00 | Bio2/prog/EM_SUB.C | n/a |
| `80015614` | `80015614` | `80015548` | `80015548` | Goto00_ck | Bio2/prog/EM_SUB.C | n/a |
| `8001569C` | `8001569C` | `800155D0` | `800155D0` | Goto01 | Bio2/prog/EM_SUB.C | n/a |
| `80015714` | `80015714` | `80015648` | `80015648` | Goto01_ck | Bio2/prog/EM_SUB.C | n/a |
| `80015758` | `80015758` | `8001568C` | `8001568C` | Dir_pos_ck | Bio2/prog/EM_SUB.C | n/a |
| `800157D4` | `800157D4` | `80015708` | `80015708` | L_pos_ckXZ | Bio2/prog/EM_SUB.C | n/a |
| `80015834` | `80015834` | `80015768` | `80015768` | L_pos_ckXZM | Bio2/prog/EM_SUB.C | n/a |
| `80015910` | `80015910` | `80015844` | `80015844` | Cdir_ck | Bio2/prog/EM_SUB.C | n/a |
| `80015930` | `80015930` | `80015864` | `80015864` | Cdir_ck2 | Bio2/prog/EM_SUB.C | n/a |
| `8001598C` | `8001598C` | `800158C0` | `800158C0` | Gacha_ch | Bio2/prog/EM_SUB.C | n/a |
| `800159A4` | `800159A4` | `800158D8` | `800158D8` | Sikai_ck | Bio2/prog/EM_SUB.C | n/a |
| `80015B94` | `80015B94` | `80015AC8` | `80015AC8` | Set_base_pos | Bio2/prog/EM_SUB.C | n/a |
| `80015CB8` | `80015CB8` | `80015BEC` | `80015BEC` | Null_pos_set | Bio2/prog/EM_SUB.C | n/a |
| `80015DB0` | `80015DB0` | `80015CE4` | `80015CE4` | get_null_pos | Bio2/prog/EM_SUB.C | n/a |
| `80015E7C` | `80015E7C` | `80015DB0` | `80015DB0` | Spd_get | Bio2/prog/EM_SUB.C | n/a |
| `80015FE8` | `80015FE8` | `80015F1C` | `80015F1C` | Rnd | Bio2/prog/EM_SUB.C | n/a |
| `80016028` | `80016028` | `80015F5C` | `80015F5C` | Em_seq_sound | Bio2/prog/EM_SUB.C | n/a |
| `80016068` | `80016068` | `80015F9C` | `80015F9C` | Tex_Ani_move | Bio2/prog/EM_SUB.C | n/a |
| `80016200` | `80016200` | `80016134` | `80016134` | Foot_set_pl | Bio2/prog/EM_SUB.C | n/a |
| `8001633C` | `8001633C` | `80016270` | `80016270` | Kage_work_init | Bio2/prog/EM_SUB.C | n/a |
| `8001645C` | `8001645C` | `80016390` | `80016390` | Kage_work9_init | Bio2/prog/EM_SUB.C | n/a |
| `80016480` | `80016480` | `800163B4` | `800163B4` | Kage_work_set | Bio2/prog/EM_SUB.C | n/a |
| `8001653C` | `8001653C` | `80016470` | `80016470` | Kage_work9_set | Bio2/prog/EM_SUB.C | n/a |
| `800168B4` | `800168B4` | `800167E8` | `800167E8` | MulKage | Bio2/prog/EM_SUB.C | n/a |
| `8001699C` | `8001699C` | `800168D0` | `800168D0` | Kage_work_sort | Bio2/prog/EM_SUB.C | n/a |
| `80016C14` | `80016C14` | `80016B48` | `80016B48` | Kage_work9_sort | Bio2/prog/EM_SUB.C | n/a |
| `80016FE4` | `80016FE4` | `80016F18` | `80016F18` | Kage_work_color_set | Bio2/prog/EM_SUB.C | n/a |
| `8001700C` | `8001700C` | `80016F40` | `80016F40` | Kage_work9_color_set | Bio2/prog/EM_SUB.C | n/a |
| `80017054` | `80017054` | `80016F88` | `80016F88` | Texture_Move | Bio2/prog/EM_SUB.C | n/a |
| `800171D0` | `800171D0` | `80017104` | `80017104` | Texture_Move_GT3 | Bio2/prog/EM_SUB.C | n/a |
| `800172F8` | `800172F8` | `8001722C` | `8001722C` | Texture_Move_GT4 | Bio2/prog/EM_SUB.C | n/a |
| `8001745C` | `8001745C` | `80017390` | `80017390` | Texture_Move_GT4_up | Bio2/prog/EM_SUB.C | n/a |
| `800177C0` | `800177C0` | `800176F4` | `800176F4` | Rot_neck | Bio2/prog/EM_SUB.C | n/a |
| `80017D98` | `80017D98` | `80017CCC` | `80017CCC` | Rot_neck_em | Bio2/prog/EM_SUB.C | n/a |
| `80017FDC` | `80017FDC` | `80017F10` | `80017F10` | Rot_neck_em_n | Bio2/prog/EM_SUB.C | n/a |
| `8001820C` | `8001820C` | `80018140` | `80018140` | Neck_Dir_ZY | Bio2/prog/EM_SUB.C | n/a |
| `80018378` | `80018378` | `800182AC` | `800182AC` | Op_PartsSort00 | Bio2/prog/EM_SUB.C | n/a |
| `8001844C` | `8001844C` | `80018380` | `80018380` | Op_PartsSort05 | Bio2/prog/EM_SUB.C | n/a |
| `80018648` | `80018648` | `8001857C` | `8001857C` | Op_PartsSort06 | Bio2/prog/EM_SUB.C | n/a |
| `80018728` | `80018728` | `8001865C` | `8001865C` | Kami_rot05 | Bio2/prog/EM_SUB.C | n/a |
| `80018CC8` | `80018CC8` | `80018BFC` | `80018BFC` | W_rot | Bio2/prog/EM_SUB.C | n/a |
| `80018D64` | `80018D64` | `80018C98` | `80018C98` | W_rot_x | Bio2/prog/EM_SUB.C | n/a |
| `80018E08` | `80018E08` | `80018D3C` | `80018D3C` | Rbj_set | Bio2/prog/EM_SUB.C | n/a |
| `80018FB0` | `80018FB0` | `80018EE4` | `80018EE4` | Em_dead_flg_on | Bio2/prog/EM_SUB.C | n/a |
| `80019024` | `80019024` | `80018F58` | `80018F58` | Aida_Jh_init | Bio2/prog/EM_SUB.C | n/a |
| `800190C0` | `800190C0` | `80018FF4` | `80018FF4` | Aida_Jh_move | Bio2/prog/EM_SUB.C | n/a |
| `800193C0` | `800193C0` | `800192F4` | `800192F4` | Kg_Jh_init | Bio2/prog/EM_SUB.C | n/a |
| `800193F0` | `800193F0` | `80019324` | `80019324` | Kg_Jh_move | Bio2/prog/EM_SUB.C | n/a |
| `80019440` | `80019440` | `80019374` | `80019374` | Pl_jh_init | Bio2/prog/EM_SUB.C | n/a |
| `80019470` | `80019470` | `800193A4` | `800193A4` | Pl_jh_move | Bio2/prog/EM_SUB.C | n/a |
| `80019628` | `80019628` | `8001955C` | `8001955C` | Jh_set | Bio2/prog/EM_SUB.C | n/a |
| `800197F4` | `800197F4` | `80019728` | `80019728` | MulJh | Bio2/prog/EM_SUB.C | n/a |
| `80019B3C` | `80019B3C` | `80019A70` | `80019A70` | Aida_Jh_sort | Bio2/prog/EM_SUB.C | n/a |
| `80019CD0` | `80019CD0` | `80019C04` | `80019C04` | Jh_sort | Bio2/prog/EM_SUB.C | n/a |

### Bio2/prog/EM_SUB2.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `8001A0E0` | `8001A0E0` | `8001A014` | `8001A014` | Approach | Bio2/prog/EM_SUB2.C | n/a |
| `8001A1E0` | `8001A1E0` | `8001A114` | `8001A114` | Approach_one | Bio2/prog/EM_SUB2.C | n/a |
| `8001A240` | `8001A240` | `8001A174` | `8001A174` | Mot_play | Bio2/prog/EM_SUB2.C | n/a |
| `8001A2A4` | `8001A2A4` | `8001A1D8` | `8001A1D8` | Mot_play2 | Bio2/prog/EM_SUB2.C | n/a |
| `8001A308` | `8001A308` | `8001A23C` | `8001A23C` | Mot_play_init | Bio2/prog/EM_SUB2.C | n/a |
| `8001A330` | `8001A330` | `8001A264` | `8001A264` | Mot_play_sp | Bio2/prog/EM_SUB2.C | n/a |
| `8001A3E8` | `8001A3E8` | `8001A31C` | `8001A31C` | Mot_play2_sp | Bio2/prog/EM_SUB2.C | n/a |
| `8001A4A0` | `8001A4A0` | `8001A3D4` | `8001A3D4` | Mot_play2_spxz | Bio2/prog/EM_SUB2.C | n/a |
| `8001A558` | `8001A558` | `8001A48C` | `8001A48C` | Em_init_super | Bio2/prog/EM_SUB2.C | n/a |
| `8001A58C` | `8001A58C` | `8001A4C0` | `8001A4C0` | Branch | Bio2/prog/EM_SUB2.C | n/a |
| `8001A5C0` | `8001A5C0` | `8001A4F4` | `8001A4F4` | Ck_em_id | Bio2/prog/EM_SUB2.C | n/a |
| `8001A644` | `8001A644` | `8001A578` | `8001A578` | Goto00_super | Bio2/prog/EM_SUB2.C | n/a |
| `8001A858` | `8001A858` | `8001A78C` | `8001A78C` | Goto01_super | Bio2/prog/EM_SUB2.C | n/a |
| `8001A9BC` | `8001A9BC` | `8001A8F0` | `8001A8F0` | Get_parts_world_dir | Bio2/prog/EM_SUB2.C | n/a |

### Bio2/prog/EM_SET.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `8001AA38` | `8001AA38` | `8001A96C` | `8001A96C` | Enemy_work_set | Bio2/prog/EM_SET.C | n/a |
| `8001AAA0` | `8001AAA0` | `8001A9D4` | `8001A9D4` | Em_set | Bio2/prog/EM_SET.C | n/a |
| `8001AAA8` | `8001AAA8` | `8001A9DC` | `8001A9DC` | Emd_load | Bio2/prog/EM_SET.C | n/a |
| `8001AD3C` | `8001AD3C` | `8001AC70` | `8001AC70` | Set_enemy_work | Bio2/prog/EM_SET.C | n/a |
| `8001B250` | `8001B250` | `8001B184` | `8001B184` | Kill_enemy_work | Bio2/prog/EM_SET.C | n/a |
| `8001B274` | `8001B274` | `8001B1A8` | `8001B1A8` | Em_move_tbl_set | Bio2/prog/EM_SET.C | n/a |
| `8001B710` | `8001B710` | `8001B644` | `8001B644` | Em_bin_load | Bio2/prog/EM_SET.C | n/a |
| `8001B934` | `8001B934` | `8001B868` | `8001B868` | Emd_load_file | Bio2/prog/EM_SET.C | n/a |

### Bio2/prog/ESP.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `8001BABC` | `8001BABC` | `8001B9F0` | `8001B9F0` | Esp_init_C | Bio2/prog/ESP.C | n/a |
| `8001BBA4` | `8001BBA4` | `8001BAD8` | `8001BAD8` | Esp_init_R | Bio2/prog/ESP.C | n/a |
| `8001BCA0` | `8001BCA0` | `8001BBD4` | `8001BBD4` | Esp_data_set0 | Bio2/prog/ESP.C | n/a |
| `8001BF10` | `8001BF10` | `8001BE44` | `8001BE44` | Esp_call | Bio2/prog/ESP.C | n/a |
| `8001C224` | `8001C224` | `8001C158` | `8001C158` | Esp_call3D | Bio2/prog/ESP.C | n/a |
| `8001C56C` | `8001C56C` | `8001C4A0` | `8001C4A0` | Esp_call3D2 | Bio2/prog/ESP.C | n/a |
| `8001C8C4` | `8001C8C4` | `8001C7F8` | `8001C7F8` | Esp_call2 | Bio2/prog/ESP.C | n/a |
| `8001CBE8` | `8001CBE8` | `8001CB1C` | `8001CB1C` | Esp_call3 | Bio2/prog/ESP.C | n/a |
| `8001CEFC` | `8001CEFC` | `8001CE30` | `8001CE30` | Esp_kill | Bio2/prog/ESP.C | n/a |
| `8001CFBC` | `8001CFBC` | `8001CEF0` | `8001CEF0` | Esp_kill2 | Bio2/prog/ESP.C | n/a |
| `8001CFFC` | `8001CFFC` | `8001CF30` | `8001CF30` | Esp_die | Bio2/prog/ESP.C | n/a |
| `8001D07C` | `8001D07C` | `8001CFB0` | `8001CFB0` | Esp_kill_all | Bio2/prog/ESP.C | n/a |
| `8001D0AC` | `8001D0AC` | `8001CFE0` | `8001CFE0` | Esp_ctrl | Bio2/prog/ESP.C | n/a |
| `8001D15C` | `8001D15C` | `8001D090` | `8001D090` | Esp_ctrl2 | Bio2/prog/ESP.C | n/a |
| `8001D180` | `8001D180` | `8001D0B4` | `8001D0B4` | Esp_ctrl3 | Bio2/prog/ESP.C | n/a |
| `8001D240` | `8001D240` | `8001D174` | `8001D174` | Esp_ctrl4 | Bio2/prog/ESP.C | n/a |
| `8001D300` | `8001D300` | `8001D234` | `8001D234` | Esp_move | Bio2/prog/ESP.C | n/a |
| `8001D68C` | `8001D68C` | `8001D5C0` | `8001D5C0` | Esp_pos | Bio2/prog/ESP.C | n/a |
| `8001D894` | `8001D894` | `8001D7C8` | `8001D7C8` | Esp_pos_matrix | Bio2/prog/ESP.C | n/a |

### Bio2/prog/ESP_R.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `8001DC28` | `8001DC28` | `8001DB5C` | `8001DB5C` | Esp_00 | Bio2/prog/ESP_R.C | n/a |
| `8001DC30` | `8001DC30` | `8001DB64` | `8001DB64` | Esp_01 | Bio2/prog/ESP_R.C | n/a |
| `8001DD2C` | `8001DD2C` | `8001DC60` | `8001DC60` | Esp_02 | Bio2/prog/ESP_R.C | n/a |
| `8001DE88` | `8001DE88` | `8001DDBC` | `8001DDBC` | Esp_03 | Bio2/prog/ESP_R.C | n/a |
| `8001DF50` | `8001DF50` | `8001DE84` | `8001DE84` | Esp_04 | Bio2/prog/ESP_R.C | n/a |
| `8001DF90` | `8001DF90` | `8001DEC4` | `8001DEC4` | Esp_05 | Bio2/prog/ESP_R.C | n/a |
| `8001E11C` | `8001E11C` | `8001E050` | `8001E050` | Esp_06 | Bio2/prog/ESP_R.C | n/a |
| `8001E154` | `8001E154` | `8001E088` | `8001E088` | Esp_07 | Bio2/prog/ESP_R.C | n/a |
| `8001E200` | `8001E200` | `8001E134` | `8001E134` | Esp_08 | Bio2/prog/ESP_R.C | n/a |
| `8001E390` | `8001E390` | `8001E2C4` | `8001E2C4` | Esp_09 | Bio2/prog/ESP_R.C | n/a |
| `8001E3C4` | `8001E3C4` | `8001E2F8` | `8001E2F8` | Esp_0a | Bio2/prog/ESP_R.C | n/a |
| `8001E4B4` | `8001E4B4` | `8001E3E8` | `8001E3E8` | Esp_0b | Bio2/prog/ESP_R.C | n/a |
| `8001E638` | `8001E638` | `8001E56C` | `8001E56C` | Esp_0c | Bio2/prog/ESP_R.C | n/a |
| `8001E898` | `8001E898` | `8001E7CC` | `8001E7CC` | Esp_0d | Bio2/prog/ESP_R.C | n/a |
| `8001E8B0` | `8001E8B0` | `8001E7E4` | `8001E7E4` | Esp_0e | Bio2/prog/ESP_R.C | n/a |
| `8001ED9C` | `8001ED9C` | `8001ECD0` | `8001ECD0` | Esp_0f | Bio2/prog/ESP_R.C | n/a |
| `8001F128` | `8001F128` | `8001F05C` | `8001F05C` | Esp_10 | Bio2/prog/ESP_R.C | n/a |
| `8001F198` | `8001F198` | `8001F0CC` | `8001F0CC` | Esp_11 | Bio2/prog/ESP_R.C | n/a |
| `8001F2A0` | `8001F2A0` | `8001F1D4` | `8001F1D4` | Esp_12 | Bio2/prog/ESP_R.C | n/a |
| `8001F2C0` | `8001F2C0` | `8001F1F4` | `8001F1F4` | Esp_13 | Bio2/prog/ESP_R.C | n/a |
| `8001F530` | `8001F530` | `8001F464` | `8001F464` | Esp_14 | Bio2/prog/ESP_R.C | n/a |
| `8001F5A4` | `8001F5A4` | `8001F4D8` | `8001F4D8` | Esp_15 | Bio2/prog/ESP_R.C | n/a |
| `8001F634` | `8001F634` | `8001F568` | `8001F568` | Esp_16 | Bio2/prog/ESP_R.C | n/a |
| `8001F6A4` | `8001F6A4` | `8001F5D8` | `8001F5D8` | Esp_17 | Bio2/prog/ESP_R.C | n/a |
| `8001F6E0` | `8001F6E0` | `8001F614` | `8001F614` | Esp_18 | Bio2/prog/ESP_R.C | n/a |
| `8001FA08` | `8001FA08` | `8001F93C` | `8001F93C` | Esp_19 | Bio2/prog/ESP_R.C | n/a |
| `8001FA6C` | `8001FA6C` | `8001F9A0` | `8001F9A0` | Esp_1a | Bio2/prog/ESP_R.C | n/a |
| `8001FA9C` | `8001FA9C` | `8001F9D0` | `8001F9D0` | Esp_1b | Bio2/prog/ESP_R.C | n/a |
| `8001FBD0` | `8001FBD0` | `8001FB04` | `8001FB04` | Esp_1c | Bio2/prog/ESP_R.C | n/a |
| `8001FD5C` | `8001FD5C` | `8001FC90` | `8001FC90` | Esp_1d | Bio2/prog/ESP_R.C | n/a |
| `8001FECC` | `8001FECC` | `8001FE00` | `8001FE00` | Esp_1e | Bio2/prog/ESP_R.C | n/a |
| `8001FF98` | `8001FF98` | `8001FECC` | `8001FECC` | Esp_1f | Bio2/prog/ESP_R.C | n/a |
| `800200B0` | `800200B0` | `8001FFE4` | `8001FFE4` | Esp_20 | Bio2/prog/ESP_R.C | n/a |
| `80020298` | `80020298` | `800201CC` | `800201CC` | Esp_21 | Bio2/prog/ESP_R.C | n/a |
| `80020364` | `80020364` | `80020298` | `80020298` | Esp_22 | Bio2/prog/ESP_R.C | n/a |
| `800204F8` | `800204F8` | `8002042C` | `8002042C` | Esp_23 | Bio2/prog/ESP_R.C | n/a |
| `80020510` | `80020510` | `80020444` | `80020444` | Esp_24 | Bio2/prog/ESP_R.C | n/a |
| `80020660` | `80020660` | `80020594` | `80020594` | Esp_25 | Bio2/prog/ESP_R.C | n/a |
| `800206E0` | `800206E0` | `80020614` | `80020614` | Esp_26 | Bio2/prog/ESP_R.C | n/a |
| `800206FC` | `800206FC` | `80020630` | `80020630` | Esp_27 | Bio2/prog/ESP_R.C | n/a |
| `80020758` | `80020758` | `8002068C` | `8002068C` | Esp_28 | Bio2/prog/ESP_R.C | n/a |
| `800207E4` | `800207E4` | `80020718` | `80020718` | Esp_29 | Bio2/prog/ESP_R.C | n/a |
| `800208B8` | `800208B8` | `800207EC` | `800207EC` | Esp_2a | Bio2/prog/ESP_R.C | n/a |
| `80020950` | `80020950` | `80020884` | `80020884` | Esp_2b | Bio2/prog/ESP_R.C | n/a |
| `800209CC` | `800209CC` | `80020900` | `80020900` | Esp_2c | Bio2/prog/ESP_R.C | n/a |
| `80020ABC` | `80020ABC` | `800209F0` | `800209F0` | Esp_2d | Bio2/prog/ESP_R.C | n/a |
| `80020B60` | `80020B60` | `80020A94` | `80020A94` | Esp_2e | Bio2/prog/ESP_R.C | n/a |
| `80020C3C` | `80020C3C` | `80020B70` | `80020B70` | Esp_2f | Bio2/prog/ESP_R.C | n/a |
| `80020F3C` | `80020F3C` | `80020E70` | `80020E70` | Esp_30 | Bio2/prog/ESP_R.C | n/a |
| `800215C8` | `800215C8` | `800214FC` | `800214FC` | Esp_31 | Bio2/prog/ESP_R.C | n/a |
| `80021970` | `80021970` | `800218A4` | `800218A4` | Esp_32 | Bio2/prog/ESP_R.C | n/a |
| `800219B4` | `800219B4` | `800218E8` | `800218E8` | Esp_33 | Bio2/prog/ESP_R.C | n/a |
| `80021A48` | `80021A48` | `8002197C` | `8002197C` | Esp_34 | Bio2/prog/ESP_R.C | n/a |
| `80021B00` | `80021B00` | `80021A34` | `80021A34` | Esp_35 | Bio2/prog/ESP_R.C | n/a |
| `80021CE4` | `80021CE4` | `80021C18` | `80021C18` | Esp_36 | Bio2/prog/ESP_R.C | n/a |
| `80021D24` | `80021D24` | `80021C58` | `80021C58` | Esp_37 | Bio2/prog/ESP_R.C | n/a |
| `80021E14` | `80021E14` | `80021D48` | `80021D48` | Esp_38 | Bio2/prog/ESP_R.C | n/a |
| `80022094` | `80022094` | `80021FC8` | `80021FC8` | Esp_39 | Bio2/prog/ESP_R.C | n/a |
| `80022254` | `80022254` | `80022188` | `80022188` | Esp_3a | Bio2/prog/ESP_R.C | n/a |
| `800223F8` | `800223F8` | `8002232C` | `8002232C` | Esp_3b | Bio2/prog/ESP_R.C | n/a |
| `80022454` | `80022454` | `80022388` | `80022388` | Esp_3c | Bio2/prog/ESP_R.C | n/a |
| `80022474` | `80022474` | `800223A8` | `800223A8` | Esp_3d | Bio2/prog/ESP_R.C | n/a |
| `8002256C` | `8002256C` | `800224A0` | `800224A0` | Esp_3e | Bio2/prog/ESP_R.C | n/a |
| `800226AC` | `800226AC` | `800225E0` | `800225E0` | Esp_3f | Bio2/prog/ESP_R.C | n/a |
| `80022728` | `80022728` | `8002265C` | `8002265C` | Esp_40 | Bio2/prog/ESP_R.C | n/a |
| `80022774` | `80022774` | `800226A8` | `800226A8` | Esp_41 | Bio2/prog/ESP_R.C | n/a |
| `800228D8` | `800228D8` | `8002280C` | `8002280C` | Esp_42 | Bio2/prog/ESP_R.C | n/a |
| `800229E4` | `800229E4` | `80022918` | `80022918` | Esp_43 | Bio2/prog/ESP_R.C | n/a |
| `80022ABC` | `80022ABC` | `800229F0` | `800229F0` | Esp_44 | Bio2/prog/ESP_R.C | n/a |
| `80022EBC` | `80022EBC` | `80022DF0` | `80022DF0` | Esp_45 | Bio2/prog/ESP_R.C | n/a |
| `80023204` | `80023204` | `80023138` | `80023138` | Esp_46 | Bio2/prog/ESP_R.C | n/a |
| `80023554` | `80023554` | `80023488` | `80023488` | Esp_47 | Bio2/prog/ESP_R.C | n/a |
| `8002373C` | `8002373C` | `80023670` | `80023670` | Esp_48 | Bio2/prog/ESP_R.C | n/a |
| `8002387C` | `8002387C` | `800237B0` | `800237B0` | Esp_49 | Bio2/prog/ESP_R.C | n/a |
| `800238E4` | `800238E4` | `80023818` | `80023818` | Esp_4a | Bio2/prog/ESP_R.C | n/a |
| `800239C4` | `800239C4` | `800238F8` | `800238F8` | Esp_4b | Bio2/prog/ESP_R.C | n/a |
| `80023B94` | `80023B94` | `80023AC8` | `80023AC8` | Esp_4c | Bio2/prog/ESP_R.C | n/a |
| `80023C70` | `80023C70` | `80023BA4` | `80023BA4` | Esp_4d | Bio2/prog/ESP_R.C | n/a |
| `800241C8` | `800241C8` | `800240FC` | `800240FC` | Esp_4e | Bio2/prog/ESP_R.C | n/a |
| `8002434C` | `8002434C` | `80024280` | `80024280` | Esp_4f | Bio2/prog/ESP_R.C | n/a |
| `8002453C` | `8002453C` | `80024470` | `80024470` | Esp_50 | Bio2/prog/ESP_R.C | n/a |
| `800246E8` | `800246E8` | `8002461C` | `8002461C` | Esp_51 | Bio2/prog/ESP_R.C | n/a |
| `80024818` | `80024818` | `8002474C` | `8002474C` | Esp_52 | Bio2/prog/ESP_R.C | n/a |
| `800252B8` | `800252B8` | `800251EC` | `800251EC` | Esp_53 | Bio2/prog/ESP_R.C | n/a |
| `80025348` | `80025348` | `8002527C` | `8002527C` | Esp_54 | Bio2/prog/ESP_R.C | n/a |
| `8002539C` | `8002539C` | `800252D0` | `800252D0` | Esp_55 | Bio2/prog/ESP_R.C | n/a |
| `80025408` | `80025408` | `8002533C` | `8002533C` | Esp_56 | Bio2/prog/ESP_R.C | n/a |
| `8002563C` | `8002563C` | `80025570` | `80025570` | Esp_57 | Bio2/prog/ESP_R.C | n/a |
| `80025754` | `80025754` | `80025688` | `80025688` | Esp_58 | Bio2/prog/ESP_R.C | n/a |
| `8002575C` | `8002575C` | `80025690` | `80025690` | Esp_59 | Bio2/prog/ESP_R.C | n/a |
| `80025764` | `80025764` | `80025698` | `80025698` | Esp_5a | Bio2/prog/ESP_R.C | n/a |
| `8002576C` | `8002576C` | `800256A0` | `800256A0` | Esp_5b | Bio2/prog/ESP_R.C | n/a |
| `80025774` | `80025774` | `800256A8` | `800256A8` | Esp_5c | Bio2/prog/ESP_R.C | n/a |
| `8002577C` | `8002577C` | `800256B0` | `800256B0` | Esp_5d | Bio2/prog/ESP_R.C | n/a |
| `80025784` | `80025784` | `800256B8` | `800256B8` | Esp_5e | Bio2/prog/ESP_R.C | n/a |
| `8002578C` | `8002578C` | `800256C0` | `800256C0` | Esp_5f | Bio2/prog/ESP_R.C | n/a |

### Bio2/prog/GAME.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80025794` | `80025794` | `800256C8` | `800256C8` | Game_loop | Bio2/prog/GAME.C | n/a |
| `80026B2C` | `80026B2C` | `80026AA4` | `80026AA4` | Game_pad_wait_task | Bio2/prog/GAME.C | n/a |
| `80026B7C` | `80026B7C` | `80026AF4` | `80026AF4` | Set_door | Bio2/prog/GAME.C | n/a |
| `80026ED8` | `80026ED8` | `80026E50` | `80026E50` | Gun_light_set | Bio2/prog/GAME.C | n/a |
| `800270EC` | `800270EC` | `80027064` | `80027064` | Gun_light_reset | Bio2/prog/GAME.C | n/a |

### Bio2/prog/JOINT.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80027160` | `80027160` | `800270D8` | `800270D8` | Joint_trans2 | Bio2/prog/JOINT.C | n/a |
| `80027434` | `80027434` | `800273AC` | `800273AC` | ko_joint_trans2 | Bio2/prog/JOINT.C | n/a |
| `80027BEC` | `80027BEC` | `80027B64` | `80027B64` | SortGT3_neo | Bio2/prog/JOINT.C | n/a |
| `80027DBC` | `80027DBC` | `80027D34` | `80027D34` | SortGT4_neo | Bio2/prog/JOINT.C | n/a |
| `80027FF0` | `80027FF0` | `80027F68` | `80027F68` | ko_joint_trans3 | Bio2/prog/JOINT.C | n/a |
| `80028324` | `80028324` | `8002829C` | `8002829C` | PartsWork_set | Bio2/prog/JOINT.C | n/a |
| `80028368` | `80028368` | `800282E0` | `800282E0` | PartsWork_link | Bio2/prog/JOINT.C | n/a |
| `80028648` | `80028648` | `800285C0` | `800285C0` | Init_Parts_work | Bio2/prog/JOINT.C | n/a |
| `80028794` | `80028794` | `8002870C` | `8002870C` | Parts_work_kan_init | Bio2/prog/JOINT.C | n/a |
| `800289B4` | `800289B4` | `8002892C` | `8002892C` | Mem_ck_Parts_work | Bio2/prog/JOINT.C | n/a |
| `80028A24` | `80028A24` | `8002899C` | `8002899C` | Joint_pos_trans | Bio2/prog/JOINT.C | n/a |
| `80028AD8` | `80028AD8` | `80028A50` | `80028A50` | Parts_down | Bio2/prog/JOINT.C | n/a |
| `80028DAC` | `80028DAC` | `80028D24` | `80028D24` | Parts_bomb | Bio2/prog/JOINT.C | n/a |
| `80028EA4` | `80028EA4` | `80028E1C` | `80028E1C` | Parts_ryu | Bio2/prog/JOINT.C | n/a |
| `80028F48` | `80028F48` | `80028EC0` | `80028EC0` | HMatrix | Bio2/prog/JOINT.C | n/a |
| `80029120` | `80029120` | `80029098` | `80029098` | HMatrix1 | Bio2/prog/JOINT.C | n/a |
| `8002940C` | `8002940C` | `80029384` | `80029384` | Model_color_plus | Bio2/prog/JOINT.C | n/a |
| `8002959C` | `8002959C` | `80029514` | `80029514` | Joint_move | Bio2/prog/JOINT.C | n/a |
| `80029614` | `80029614` | `8002958C` | `8002958C` | J_seq | Bio2/prog/JOINT.C | n/a |
| `80029B70` | `80029B70` | `80029AE8` | `80029AE8` | hokan_svec | Bio2/prog/JOINT.C | n/a |
| `80029C94` | `80029C94` | `80029C0C` | `80029C0C` | Pl_set_packet | Bio2/prog/JOINT.C | n/a |
| `80029E10` | `80029E10` | `80029D88` | `80029D88` | Joint_move_p | Bio2/prog/JOINT.C | n/a |
| `8002A490` | `8002A490` | `8002A408` | `8002A408` | Joint_move2 | Bio2/prog/JOINT.C | n/a |
| `8002A508` | `8002A508` | `8002A480` | `8002A480` | J_seq2 | Bio2/prog/JOINT.C | n/a |
| `8002A9C8` | `8002A9C8` | `8002A940` | `8002A940` | Joint_move_skip | Bio2/prog/JOINT.C | n/a |

### Bio2/prog/LINE_SCR.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `8002AA28` | `8002AA28` | `8002A9A0` | `8002A9A0` | Scr_effect | Bio2/prog/LINE_SCR.C | n/a |
| `8002AA6C` | `8002AA6C` | `8002A9E4` | `8002A9E4` | Scr_quake | Bio2/prog/LINE_SCR.C | n/a |
| `8002AB84` | `8002AB84` | `8002AAFC` | `8002AAFC` | Scr_rasta | Bio2/prog/LINE_SCR.C | n/a |
| `8002AC94` | `8002AC94` | `8002AC0C` | `8002AC0C` | line_trans | Bio2/prog/LINE_SCR.C | n/a |
| `8002ADDC` | `8002ADDC` | `8002AD54` | `8002AD54` | line_scr_end | Bio2/prog/LINE_SCR.C | n/a |
| `8002AE10` | `8002AE10` | `8002AD88` | `8002AD88` | line_mode_set | Bio2/prog/LINE_SCR.C | n/a |
| `8002AEC8` | `8002AEC8` | `8002AE40` | `8002AE40` | Line_work_init | Bio2/prog/LINE_SCR.C | n/a |

### Bio2/prog/MAIN.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `8002AEE0` | `8002AEE0` | `8002AE58` | `8002AE58` | main | Bio2/prog/MAIN.C | n/a |
| `8002B48C` | `8002B48C` | `8002B35C` | `8002B35C` | Init_system | Bio2/prog/MAIN.C | n/a |
| `8002B6AC` | `8002B6AC` | `8002B57C` | `8002B57C` | InitGeom_func | Bio2/prog/MAIN.C | n/a |
| `8002B6D4` | `8002B6D4` | `8002B5A4` | `8002B5A4` | Init_main | Bio2/prog/MAIN.C | n/a |
| `8002B968` | `8002B968` | `8002B838` | `8002B838` | Swap_Cbuff | Bio2/prog/MAIN.C | n/a |
| `8002BDA8` | `8002BDA8` | `8002BC78` | `8002BC78` | Bg_set_mode | Bio2/prog/MAIN.C | n/a |
| `8002BDF4` | `8002BDF4` | `8002BCC4` | `8002BCC4` | Bg_draw | Bio2/prog/MAIN.C | n/a |
| `8002C1A0` | `8002C1A0` | `8002C070` | `8002C070` | Fade_set | Bio2/prog/MAIN.C | n/a |
| `8002C2B0` | `8002C2B0` | `8002C180` | `8002C180` | Fade_adjust | Bio2/prog/MAIN.C | n/a |
| `8002C324` | `8002C324` | `8002C1F4` | `8002C1F4` | Fade_off | Bio2/prog/MAIN.C | n/a |
| `8002C350` | `8002C350` | `8002C220` | `8002C220` | Fade_status | Bio2/prog/MAIN.C | n/a |
| `8002C378` | `8002C378` | `8002C248` | `8002C248` | System_trans | Bio2/prog/MAIN.C | n/a |
| `8002C610` | `8002C610` | `8002C4E0` | `8002C4E0` | Init_global | Bio2/prog/MAIN.C | n/a |
| `8002C6B4` | `8002C6D0` | `8002C58C` | `8002C5A8` | Cut_check | Bio2/prog/MAIN.C | n/a |
| `8002C7AC` | `8002C7C8` | `8002C684` | `8002C6A0` | Cut_change | Bio2/prog/MAIN.C | n/a |
| `8002C7DC` | `8002C7F8` | `8002C6B4` | `8002C6D0` | Ccut_search | Bio2/prog/MAIN.C | n/a |
| `8002C820` | `8002C83C` | `8002C6F8` | `8002C714` | Hit_ck_point4 | Bio2/prog/MAIN.C | n/a |
| `8002C904` | `8002C920` | `8002C7DC` | `8002C7F8` | Hit_ck_box | Bio2/prog/MAIN.C | n/a |
| `8002C94C` | `8002C968` | `8002C824` | `8002C840` | Card_event_set | Bio2/prog/MAIN.C | n/a |
| `8002CAC4` | `8002CAE0` | `8002C99C` | `8002C9B8` | Logo | Bio2/prog/MAIN.C | n/a |

### Bio2/prog/MD_SUB.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `8002CBC4` | `8002CBE0` | `8002CA9C` | `8002CAB8` | PresetObjectGT3_neo | Bio2/prog/MD_SUB.C | n/a |
| `8002CD24` | `8002CD40` | `8002CBFC` | `8002CC18` | PresetObjectGT4_neo | Bio2/prog/MD_SUB.C | n/a |
| `8002CE94` | `8002CEB0` | `8002CD6C` | `8002CD88` | CompM | Bio2/prog/MD_SUB.C | n/a |
| `8002CFD8` | `8002CFF4` | `8002CEB0` | `8002CECC` | mapModelingData | Bio2/prog/MD_SUB.C | n/a |
| `8002D030` | `8002D04C` | `8002CF08` | `8002CF24` | MulLMatrix | Bio2/prog/MD_SUB.C | n/a |
| `8002D0E8` | `8002D104` | `8002CFC0` | `8002CFDC` | SortGT3_lno | Bio2/prog/MD_SUB.C | n/a |
| `8002D244` | `8002D260` | `8002D11C` | `8002D138` | SortGT4_lno | Bio2/prog/MD_SUB.C | n/a |
| `8002D3C8` | `8002D3E4` | `8002D2A0` | `8002D2BC` | Bomb_Parts_SortGT3 | Bio2/prog/MD_SUB.C | n/a |
| `8002D718` | `8002D734` | `8002D5F0` | `8002D60C` | Bomb_Parts_SortGT4 | Bio2/prog/MD_SUB.C | n/a |
| `8002DA80` | `8002DA9C` | `8002D958` | `8002D974` | Ryu_Parts_SortGT3 | Bio2/prog/MD_SUB.C | n/a |
| `8002DDF0` | `8002DE0C` | `8002DCC8` | `8002DCE4` | Ryu_Parts_SortGT4 | Bio2/prog/MD_SUB.C | n/a |
| `8002E1B4` | `8002E1D0` | `8002E08C` | `8002E0A8` | mirror_TMD_GT3 | Bio2/prog/MD_SUB.C | n/a |
| `8002E1FC` | `8002E218` | `8002E0D4` | `8002E0F0` | mirror_PACKET_GT3 | Bio2/prog/MD_SUB.C | n/a |
| `8002E240` | `8002E25C` | `8002E118` | `8002E134` | mirror_TMD_GT4 | Bio2/prog/MD_SUB.C | n/a |
| `8002E288` | `8002E2A4` | `8002E160` | `8002E17C` | mirror_PACKET_GT4 | Bio2/prog/MD_SUB.C | n/a |
| `8002E2D8` | `8002E2F4` | `8002E1B0` | `8002E1CC` | Mirror_model_cp | Bio2/prog/MD_SUB.C | n/a |
| `8002E4F8` | `8002E514` | `8002E3D0` | `8002E3EC` | Init_mirror_weapon | Bio2/prog/MD_SUB.C | n/a |
| `8002E548` | `8002E564` | `8002E420` | `8002E43C` | Mirror_weapon_cp | Bio2/prog/MD_SUB.C | n/a |
| `8002E788` | `8002E7A4` | `8002E660` | `8002E67C` | Parts_work_cp | Bio2/prog/MD_SUB.C | n/a |
| `8002E93C` | `8002E958` | `8002E814` | `8002E830` | Mirror_view | Bio2/prog/MD_SUB.C | n/a |
| `8002EA40` | `8002EA5C` | `8002E918` | `8002E934` | Mirror_in_view | Bio2/prog/MD_SUB.C | n/a |
| `8002EAF8` | `8002EB14` | `8002E9D0` | `8002E9EC` | Mirror_trans | Bio2/prog/MD_SUB.C | n/a |
| `8002EC70` | `8002EC8C` | `8002EB48` | `8002EB64` | Mirror_parts_view_ck | Bio2/prog/MD_SUB.C | n/a |
| `8002ED30` | `8002ED4C` | `8002EC08` | `8002EC24` | Mirror_matrix_set | Bio2/prog/MD_SUB.C | n/a |
| `8002EEB4` | `8002EED0` | `8002ED8C` | `8002EDA8` | Late_set | Bio2/prog/MD_SUB.C | n/a |

### Bio2/prog/MIZU_SYS.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `8002EF50` | `8002EF6C` | `8002EE28` | `8002EE44` | Mizu_trans | Bio2/prog/MIZU_SYS.C | n/a |
| `8002F29C` | `8002F2B8` | `8002F174` | `8002F190` | Mizu_div_ck | Bio2/prog/MIZU_SYS.C | n/a |
| `8002F3FC` | `8002F418` | `8002F2D4` | `8002F2F0` | Mizu_div_main | Bio2/prog/MIZU_SYS.C | n/a |

### Bio2/prog/MOJIDISP.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `8002FA00` | `8002FA1C` | `8002F8D8` | `8002F8F4` | Print8 | Bio2/prog/MOJIDISP.C | n/a |
| `8002FA28` | `8002FA44` | `8002F900` | `8002F91C` | Print14 | Bio2/prog/MOJIDISP.C | n/a |
| `8002FA54` | `8002FA70` | `8002F92C` | `8002F948` | Print_main | Bio2/prog/MOJIDISP.C | n/a |
| `8002FE38` | `8002FE54` | `8002FD10` | `8002FD2C` | Mess_set | Bio2/prog/MOJIDISP.C | n/a |
| `8003022C` | `80030248` | `80030104` | `80030120` | Moji_trans_main | Bio2/prog/MOJIDISP.C | n/a |
| `8003027C` | `80030298` | `80030154` | `80030170` | Mess_disp | Bio2/prog/MOJIDISP.C | n/a |
| `80030844` | `80030860` | `8003071C` | `80030738` | Branch_disp | Bio2/prog/MOJIDISP.C | n/a |
| `80030B9C` | `80030BB8` | `80030A74` | `80030A90` | name_ptr_set | Bio2/prog/MOJIDISP.C | n/a |
| `80030C9C` | `80030CB8` | `80030B74` | `80030B90` | mess_trans | Bio2/prog/MOJIDISP.C | n/a |
| `80031070` | `8003108C` | `80030F48` | `80030F64` | Name_disp | Bio2/prog/MOJIDISP.C | n/a |
| `800313A4` | `800313C0` | `8003127C` | `80031298` | Mess_print | Bio2/prog/MOJIDISP.C | n/a |
| `800316A8` | `800316C4` | `80031580` | `8003159C` | moji_trans_main | Bio2/prog/MOJIDISP.C | n/a |
| `80031734` | `80031750` | `8003160C` | `80031628` | moji_trans_8 | Bio2/prog/MOJIDISP.C | n/a |
| `800318A4` | `800318C0` | `8003177C` | `80031798` | moji_trans_14 | Bio2/prog/MOJIDISP.C | n/a |
| `80031AC4` | `80031AE0` | `8003199C` | `800319B8` | Moji_buff_init | Bio2/prog/MOJIDISP.C | n/a |
| `80031AF4` | `80031B10` | `800319CC` | `800319E8` | Moji_init | Bio2/prog/MOJIDISP.C | n/a |
| `80031BF0` | `80031C0C` | `80031AC8` | `80031AE4` | Moji_mode_init | Bio2/prog/MOJIDISP.C | n/a |

### Bio2/prog/MONITOR.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80031CC0` | `80031CDC` | `80031B98` | `80031BB4` | Init_scheduler | Bio2/prog/MONITOR.C | n/a |
| `80031D8C` | `80031DA8` | `80031C64` | `80031C80` | Scheduler | Bio2/prog/MONITOR.C | n/a |
| `80031E80` | `80031E9C` | `80031D58` | `80031D74` | Task_lexecute | Bio2/prog/MONITOR.C | n/a |
| `80031F00` | `80031F1C` | `80031DD8` | `80031DF4` | Task_lchain | Bio2/prog/MONITOR.C | n/a |
| `80031F6C` | `80031F88` | `80031E44` | `80031E60` | Task_execute | Bio2/prog/MONITOR.C | n/a |
| `80031F94` | `80031FB0` | `80031E6C` | `80031E88` | Task_sleep | Bio2/prog/MONITOR.C | n/a |
| `80031FE4` | `80032000` | `80031EBC` | `80031ED8` | Task_exit | Bio2/prog/MONITOR.C | n/a |
| `80032030` | `8003204C` | `80031F08` | `80031F24` | Task_kill | Bio2/prog/MONITOR.C | n/a |
| `8003208C` | `800320A8` | `80031F64` | `80031F80` | Task_chain | Bio2/prog/MONITOR.C | n/a |
| `800320E0` | `800320FC` | `80031FB8` | `80031FD4` | Task_suspend | Bio2/prog/MONITOR.C | n/a |
| `8003210C` | `80032128` | `80031FE4` | `80032000` | Task_signal | Bio2/prog/MONITOR.C | n/a |
| `80032138` | `80032154` | `80032010` | `8003202C` | Task_status | Bio2/prog/MONITOR.C | n/a |

### Bio2/prog/MOVIE.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80032150` | `8003216C` | `80032028` | `80032044` | Init_movie_work | Bio2/prog/MOVIE.C | n/a |
| `80032340` | `8003235C` | `800321FC` | `80032218` | Movie | Bio2/prog/MOVIE.C | n/a |
| `80032CE8` | `80032D04` | `80032BC8` | `80032BE4` | Open_movie | Bio2/prog/MOVIE.C | n/a |
| `80032FCC` | `80032FE8` | `80032EAC` | `80032EC8` | Play_movie | Bio2/prog/MOVIE.C | n/a |
| `80033118` | `80033134` | `80032FF8` | `80033014` | Close_movie | Bio2/prog/MOVIE.C | n/a |

### Bio2/prog/DOOR_EX.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `800335C0` | `800335DC` | `80033950` | `8003396C` | Door_main_ex | Bio2/prog/DOOR_EX.C | n/a |
| `80033674` | `80033690` | `80033A04` | `80033A20` | Door_proc_ex_init | Bio2/prog/DOOR_EX.C | n/a |
| `800339A4` | `800339C0` | `80033D34` | `80033D50` | Door_proc_ex_move | Bio2/prog/DOOR_EX.C | n/a |
| `80033B58` | `80033B74` | `80033EE8` | `80033F04` | Door_proc_ex_end | Bio2/prog/DOOR_EX.C | n/a |
| `80033D08` | `80033D24` | `80034098` | `800340B4` | Door_proc_ex_xa_wait | Bio2/prog/DOOR_EX.C | n/a |
| `80033D60` | `80033D7C` | `800340F0` | `8003410C` | Door_proc_ex_result | Bio2/prog/DOOR_EX.C | n/a |
| `8003432C` | `80034348` | `800346BC` | `800346D8` | Door_proc_ex_rcut | Bio2/prog/DOOR_EX.C | n/a |
| `8003458C` | `800345A8` | `8003491C` | `80034938` | Door_proc_ex_Set_View | Bio2/prog/DOOR_EX.C | n/a |
| `800348D0` | `800348EC` | `80034C60` | `80034C7C` | Door_proc_ex_vcut | Bio2/prog/DOOR_EX.C | n/a |
| `80034918` | `80034934` | `80034CA8` | `80034CC4` | Door_proc_ex_lit | Bio2/prog/DOOR_EX.C | n/a |
| `80034A04` | `80034A20` | `80034D94` | `80034DB0` | Door_proc_ex_next_set | Bio2/prog/DOOR_EX.C | n/a |
| `80034A84` | `80034AA0` | `80034E14` | `80034E30` | Door_proc_ex_snd_load | Bio2/prog/DOOR_EX.C | n/a |
| `80034BA8` | `80034BC4` | `80034F38` | `80034F54` | Door_proc_ex_ft4_trans | Bio2/prog/DOOR_EX.C | n/a |

### Bio2/prog/OBA.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80034D0C` | `80034D28` | `8003509C` | `800350B8` | Oba_ck_hit | Bio2/prog/OBA.C | n/a |
| `8003513C` | `80035158` | `800354CC` | `800354E8` | Oba_ck_em_at | Bio2/prog/OBA.C | n/a |
| `800352D8` | `800352F4` | `80035668` | `80035684` | Oba_ck_only | Bio2/prog/OBA.C | n/a |
| `80035408` | `80035424` | `80035798` | `800357B4` | Oba_set_ofs | Bio2/prog/OBA.C | n/a |
| `80035530` | `8003554C` | `800358C0` | `800358DC` | Oba_ck_em | Bio2/prog/OBA.C | n/a |
| `800355C4` | `800355E0` | `80035954` | `80035970` | Oba_ck_em2 | Bio2/prog/OBA.C | n/a |
| `8003567C` | `80035698` | `80035A0C` | `80035A28` | Sca_ck_em | Bio2/prog/OBA.C | n/a |

### Bio2/prog/OM.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80035710` | `8003572C` | `80035AA0` | `80035ABC` | Om_init | Bio2/prog/OM.C | n/a |
| `800357D8` | `800357F4` | `80035B68` | `80035B84` | Col_chg_init | Bio2/prog/OM.C | n/a |
| `800358F0` | `8003590C` | `80035C80` | `80035C9C` | Tex_chg_init | Bio2/prog/OM.C | n/a |
| `80035994` | `800359B0` | `80035D24` | `80035D40` | Tex_ctr | Bio2/prog/OM.C | n/a |
| `80035AD0` | `80035AEC` | `80035E60` | `80035E7C` | Col_chg | Bio2/prog/OM.C | n/a |
| `80035C98` | `80035CB4` | `80036028` | `80036044` | Tex_chg | Bio2/prog/OM.C | n/a |
| `80035F68` | `80035F84` | `800362F8` | `80036314` | Om_move | Bio2/prog/OM.C | n/a |
| `800363F0` | `8003640C` | `80036780` | `8003679C` | Om_trans | Bio2/prog/OM.C | n/a |
| `80036710` | `8003672C` | `80036AA0` | `80036ABC` | Om_move_box | Bio2/prog/OM.C | n/a |
| `80036C5C` | `80036C78` | `80036FEC` | `80037008` | Om_set_fall_dir | Bio2/prog/OM.C | n/a |
| `80036CF8` | `80036D14` | `80037088` | `800370A4` | Ob_test_load2 | Bio2/prog/OM.C | n/a |
| `80036E30` | `80036E4C` | `800371C0` | `800371DC` | Oma_set_ofs | Bio2/prog/OM.C | n/a |
| `80036EB4` | `80036ED0` | `80037244` | `80037260` | Om_explosion_set | Bio2/prog/OM.C | n/a |

### Bio2/prog/OMA.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80036EF8` | `80036F14` | `80037288` | `800372A4` | Oma_ck_oba | Bio2/prog/OMA.C | n/a |
| `80037258` | `80037274` | `800375E8` | `80037604` | Oma_ck_om | Bio2/prog/OMA.C | n/a |
| `80037450` | `8003746C` | `800377E0` | `800377FC` | Oma_ck_front | Bio2/prog/OMA.C | n/a |
| `800375C8` | `800375E4` | `80037958` | `80037974` | Oma_pl_updown_ck | Bio2/prog/OMA.C | n/a |
| `80037940` | `8003795C` | `80037CD0` | `80037CEC` | Oma_Spl_updown_ck | Bio2/prog/OMA.C | n/a |
| `80037D48` | `80037D64` | `800380D8` | `800380F4` | Oma_front_ck | Bio2/prog/OMA.C | n/a |
| `80037EAC` | `80037EC8` | `8003823C` | `80038258` | Oma_on_check | Bio2/prog/OMA.C | n/a |
| `80037F60` | `80037F7C` | `800382F0` | `8003830C` | Oma_pull | Bio2/prog/OMA.C | n/a |
| `80038664` | `80038680` | `800389F4` | `80038A10` | Oma_pull_hosei_x | Bio2/prog/OMA.C | n/a |
| `800386D0` | `800386EC` | `80038A60` | `80038A7C` | Oma_pull_hosei_z | Bio2/prog/OMA.C | n/a |
| `8003873C` | `80038758` | `80038ACC` | `80038AE8` | Oma_get_on_om | Bio2/prog/OMA.C | n/a |
| `80038818` | `80038834` | `80038BA8` | `80038BC4` | Oma_ob_pull2 | Bio2/prog/OMA.C | n/a |
| `80038950` | `8003896C` | `80038CE0` | `80038CFC` | Omd_in_check | Bio2/prog/OMA.C | n/a |
| `800389E8` | `80038A04` | `80038D78` | `80038D94` | Oma_obj_ck_all | Bio2/prog/OMA.C | n/a |
| `80038A98` | `80038AB4` | `80038E28` | `80038E44` | Oma_hit_ck_all | Bio2/prog/OMA.C | n/a |
| `80038B84` | `80038BA0` | `80038F14` | `80038F30` | Om_Jump_ck | Bio2/prog/OMA.C | n/a |

### Bio2/prog/PAD.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80038BBC` | `80038BD8` | `80038F4C` | `80038F68` | Pad_set | Bio2/prog/PAD.C | n/a |
| `80039464` | `80039480` | `800397BC` | `800397D8` | Pad_rep_set | Bio2/prog/PAD.C | n/a |
| `8003947C` | `80039498` | `800397D4` | `800397F0` | Pad_vib_set0 | Bio2/prog/PAD.C | n/a |
| `80039514` | `80039530` | `8003986C` | `80039888` | Pad_vib_set1 | Bio2/prog/PAD.C | n/a |
| `800395B8` | `800395D4` | `80039910` | `8003992C` | Pad_vib_fade_set | Bio2/prog/PAD.C | n/a |
| `80039694` | `800396B0` | `800399EC` | `80039A08` | Pad_vib_init | Bio2/prog/PAD.C | n/a |
| `800396FC` | `80039718` | `80039A54` | `80039A70` | SetPadActData | Bio2/prog/PAD.C | n/a |
| `800397B8` | `800397D4` | `80039B10` | `80039B2C` | Pad_vib_get_free | Bio2/prog/PAD.C | n/a |
| `800397E4` | `80039800` | `80039B3C` | `80039B58` | Pad_vib_count | Bio2/prog/PAD.C | n/a |

### Bio2/prog/PC_SYS.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80039818` | `80039834` | `80039B70` | `80039B8C` | Windows | Bio2/prog/PC_SYS.C | n/a |
| `800398AC` | `800398C8` | `80039C04` | `80039C20` | Keyboard_Input | Bio2/prog/PC_SYS.C | n/a |
| `80039B30` | `80039B4C` | `80039E88` | `80039EA4` | Keyboard_set | Bio2/prog/PC_SYS.C | n/a |
| `80039B88` | `80039BA4` | `80039EE0` | `80039EFC` | Keyboard | Bio2/prog/PC_SYS.C | n/a |
| `80039ED4` | `80039EF0` | `8003A22C` | `8003A248` | Wframe_in_out | Bio2/prog/PC_SYS.C | n/a |
| `8003A034` | `8003A050` | `8003A38C` | `8003A3A8` | Wframe_set | Bio2/prog/PC_SYS.C | n/a |
| `8003A148` | `8003A164` | `8003A4A0` | `8003A4BC` | Wframe_move | Bio2/prog/PC_SYS.C | n/a |
| `8003A28C` | `8003A2A8` | `8003A5E4` | `8003A600` | Get_moji_code | Bio2/prog/PC_SYS.C | n/a |
| `8003A298` | `8003A2B4` | `8003A5F0` | `8003A60C` | Cprint | Bio2/prog/PC_SYS.C | n/a |
| `8003A56C` | `8003A588` | `8003A8C4` | `8003A8E0` | Console_put | Bio2/prog/PC_SYS.C | n/a |
| `8003A5A4` | `8003A5C0` | `8003A8FC` | `8003A918` | Console_roll_up | Bio2/prog/PC_SYS.C | n/a |
| `8003A668` | `8003A684` | `8003A9C0` | `8003A9DC` | Console_clr | Bio2/prog/PC_SYS.C | n/a |
| `8003A6AC` | `8003A6C8` | `8003AA04` | `8003AA20` | Console_trans | Bio2/prog/PC_SYS.C | n/a |
| `8003A794` | `8003A7B0` | `8003AAEC` | `8003AB08` | Sprite_Trans | Bio2/prog/PC_SYS.C | n/a |
| `8003A8CC` | `8003A8E8` | `8003AC24` | `8003AC40` | Set_sp_work | Bio2/prog/PC_SYS.C | n/a |
| `8003A92C` | `8003A948` | `8003AC84` | `8003ACA0` | Dr_mode_set | Bio2/prog/PC_SYS.C | n/a |

### Bio2/prog/PC_EVENT.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `8003A9F4` | `8003AA10` | `8003AD4C` | `8003AD68` | Computer200 | Bio2/prog/PC_EVENT.C | n/a |
| `8003B264` | `8003B280` | `8003B5FC` | `8003B618` | Computer613 | Bio2/prog/PC_EVENT.C | n/a |
| `8003B7E8` | `8003B804` | `8003BC80` | `8003BC9C` | Computer_init | Bio2/prog/PC_EVENT.C | n/a |
| `8003B918` | `8003B934` | `8003BDB0` | `8003BDCC` | Computer_exit | Bio2/prog/PC_EVENT.C | n/a |

### Bio2/prog/PLAYER.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `8003B9E0` | `8003B9FC` | `8003BE78` | `8003BE94` | Pl_model_set | Bio2/prog/PLAYER.C | n/a |
| `8003BAF0` | `8003BB0C` | `8003BF88` | `8003BFA4` | Player_set | Bio2/prog/PLAYER.C | n/a |
| `8003BED8` | `8003BEF4` | `8003C370` | `8003C38C` | Pl_before | Bio2/prog/PLAYER.C | n/a |
| `8003BF7C` | `8003BF98` | `8003C414` | `8003C430` | Pl_after | Bio2/prog/PLAYER.C | n/a |
| `8003BFAC` | `8003BFC8` | `8003C444` | `8003C460` | Player_move | Bio2/prog/PLAYER.C | n/a |
| `8003C210` | `8003C22C` | `8003C6A8` | `8003C6C4` | Pl_init | Bio2/prog/PLAYER.C | n/a |
| `8003C57C` | `8003C598` | `8003CA14` | `8003CA30` | Pl_move | Bio2/prog/PLAYER.C | n/a |
| `8003C5F8` | `8003C614` | `8003CA90` | `8003CAAC` | pl_mv00_pad | Bio2/prog/PLAYER.C | n/a |
| `8003C780` | `8003C79C` | `8003CC18` | `8003CC34` | pl_mv00 | Bio2/prog/PLAYER.C | n/a |
| `8003C924` | `8003C940` | `8003CDBC` | `8003CDD8` | pl_mv01_pad | Bio2/prog/PLAYER.C | n/a |
| `8003CBDC` | `8003CBF8` | `8003D074` | `8003D090` | pl_mv01 | Bio2/prog/PLAYER.C | n/a |
| `8003CE24` | `8003CE40` | `8003D2BC` | `8003D2D8` | pl_mv02_pad | Bio2/prog/PLAYER.C | n/a |
| `8003D0E8` | `8003D104` | `8003D580` | `8003D59C` | pl_mv02 | Bio2/prog/PLAYER.C | n/a |
| `8003D3E0` | `8003D3FC` | `8003D878` | `8003D894` | pl_mv03_pad | Bio2/prog/PLAYER.C | n/a |
| `8003D5F4` | `8003D610` | `8003DA8C` | `8003DAA8` | pl_mv03 | Bio2/prog/PLAYER.C | n/a |
| `8003D96C` | `8003D988` | `8003DE04` | `8003DE20` | Lim_dir_ck | Bio2/prog/PLAYER.C | n/a |
| `8003DB38` | `8003DB54` | `8003DFD0` | `8003DFEC` | Pl_neck | Bio2/prog/PLAYER.C | n/a |
| `8003DD48` | `8003DD64` | `8003E1E0` | `8003E1FC` | pl_mv04_pad | Bio2/prog/PLAYER.C | n/a |
| `8003DFF4` | `8003E010` | `8003E48C` | `8003E4A8` | pl_mv04 | Bio2/prog/PLAYER.C | n/a |
| `8003E1D4` | `8003E1F0` | `8003E66C` | `8003E688` | pl_mv06_pad | Bio2/prog/PLAYER.C | n/a |
| `8003E1DC` | `8003E1F8` | `8003E674` | `8003E690` | pl_mv06 | Bio2/prog/PLAYER.C | n/a |
| `8003E314` | `8003E330` | `8003E7AC` | `8003E7C8` | pl_mv07_pad | Bio2/prog/PLAYER.C | n/a |
| `8003E31C` | `8003E338` | `8003E7B4` | `8003E7D0` | pl_mv07 | Bio2/prog/PLAYER.C | n/a |
| `8003E8CC` | `8003E8E8` | `8003ED64` | `8003ED80` | pl_mv08_pad | Bio2/prog/PLAYER.C | n/a |
| `8003E8DC` | `8003E8F8` | `8003ED74` | `8003ED90` | pl_mv08 | Bio2/prog/PLAYER.C | n/a |
| `8003EC60` | `8003EC7C` | `8003F0F8` | `8003F114` | pl_mv09_pad | Bio2/prog/PLAYER.C | n/a |
| `8003EC70` | `8003EC8C` | `8003F108` | `8003F124` | pl_mv09 | Bio2/prog/PLAYER.C | n/a |
| `8003F0FC` | `8003F118` | `8003F594` | `8003F5B0` | pl_mv0a_pad | Bio2/prog/PLAYER.C | n/a |
| `8003F174` | `8003F190` | `8003F60C` | `8003F628` | pl_mv0a | Bio2/prog/PLAYER.C | n/a |
| `8003F420` | `8003F43C` | `8003F8B8` | `8003F8D4` | pl_mv0b_pad | Bio2/prog/PLAYER.C | n/a |
| `8003F428` | `8003F444` | `8003F8C0` | `8003F8DC` | pl_mv0b | Bio2/prog/PLAYER.C | n/a |
| `8003F600` | `8003F61C` | `8003FA98` | `8003FAB4` | Pl_damage | Bio2/prog/PLAYER.C | n/a |
| `8003F658` | `8003F674` | `8003FAF0` | `8003FB0C` | pl_dm00 | Bio2/prog/PLAYER.C | n/a |
| `8003F778` | `8003F794` | `8003FC10` | `8003FC2C` | pl_dm01 | Bio2/prog/PLAYER.C | n/a |
| `8003F8E4` | `8003F900` | `8003FD7C` | `8003FD98` | pl_dm02 | Bio2/prog/PLAYER.C | n/a |
| `8003FC3C` | `8003FC58` | `800400D4` | `800400F0` | pl_dm03 | Bio2/prog/PLAYER.C | n/a |
| `8003FEE4` | `8003FF00` | `8004037C` | `80040398` | Pl_die | Bio2/prog/PLAYER.C | n/a |
| `8003FF3C` | `8003FF58` | `800403D4` | `800403F0` | pl_die00 | Bio2/prog/PLAYER.C | n/a |
| `8004006C` | `80040088` | `80040504` | `80040520` | Pl_Em_damage | Bio2/prog/PLAYER.C | n/a |
| `800400D0` | `800400EC` | `80040568` | `80040584` | Pl_Em_die | Bio2/prog/PLAYER.C | n/a |
| `80040134` | `80040150` | `800405CC` | `800405E8` | Pl_dead | Bio2/prog/PLAYER.C | n/a |
| `800401D4` | `800401F0` | `8004066C` | `80040688` | Pl_life_down | Bio2/prog/PLAYER.C | n/a |
| `800402F4` | `80040310` | `8004078C` | `800407A8` | Pl_life_up | Bio2/prog/PLAYER.C | n/a |
| `80040350` | `8004036C` | `800407E8` | `80040804` | Pl_view_esp_set | Bio2/prog/PLAYER.C | n/a |

### Bio2/prog/PL_WEP.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `800408C8` | `800408E4` | `80040D60` | `80040D7C` | Pl_weapon_ch | Bio2/prog/PL_WEP.C | n/a |
| `80040C40` | `80040C18` | `800410D8` | `800410B0` | Non_init | Bio2/prog/PL_WEP.C | n/a |
| `80040C48` | `80040C20` | `800410E0` | `800410B8` | Plw02_init | Bio2/prog/PL_WEP.C | n/a |
| `80040CF4` | `80040CCC` | `8004118C` | `80041164` | Plw09_init | Bio2/prog/PL_WEP.C | n/a |
| `80040D68` | `80040D40` | `80041200` | `800411D8` | Plw0c_init | Bio2/prog/PL_WEP.C | n/a |
| `80040EDC` | `80040EB4` | `80041374` | `8004134C` | Plw0f_init | Bio2/prog/PL_WEP.C | n/a |
| `80040F5C` | `80040F34` | `800413F4` | `800413CC` | Plw12_init | Bio2/prog/PL_WEP.C | n/a |
| `80041060` | `80041038` | `800414F8` | `800414D0` | Weapon_cls | Bio2/prog/PL_WEP.C | n/a |
| `80041088` | `80041060` | `80041520` | `800414F8` | Init_W_Tool | Bio2/prog/PL_WEP.C | n/a |
| `80041090` | `80041068` | `80041528` | `80041500` | W_Tool | Bio2/prog/PL_WEP.C | n/a |
| `80041098` | `80041070` | `80041530` | `80041508` | init_Weapon_at | Bio2/prog/PL_WEP.C | n/a |
| `800410CC` | `800410A4` | `80041564` | `8004153C` | Weapon_at_ck | Bio2/prog/PL_WEP.C | n/a |
| `80041B20` | `80041AF8` | `80041FB8` | `80041F90` | Set_MinMax | Bio2/prog/PL_WEP.C | n/a |
| `80041CE4` | `80041CBC` | `8004217C` | `80042154` | Attack_r_ck0 | Bio2/prog/PL_WEP.C | n/a |
| `80041EF8` | `80041ED0` | `80042390` | `80042368` | Attack_r_ck1 | Bio2/prog/PL_WEP.C | n/a |
| `80042144` | `8004211C` | `800425DC` | `800425B4` | Em_ck | Bio2/prog/PL_WEP.C | n/a |
| `80042368` | `80042340` | `80042800` | `800427D8` | Hand_ck | Bio2/prog/PL_WEP.C | n/a |
| `80042470` | `80042448` | `80042908` | `800428E0` | Mag_set | Bio2/prog/PL_WEP.C | n/a |
| `80042644` | `8004261C` | `80042ADC` | `80042AB4` | Mag_down | Bio2/prog/PL_WEP.C | n/a |
| `800428A0` | `80042878` | `80042D38` | `80042D10` | G_rot_st | Bio2/prog/PL_WEP.C | n/a |
| `800428CC` | `800428A4` | `80042D64` | `80042D3C` | G_rot | Bio2/prog/PL_WEP.C | n/a |
| `8004297C` | `80042954` | `80042E14` | `80042DEC` | Gat_lp_st | Bio2/prog/PL_WEP.C | n/a |
| `800429C0` | `80042998` | `80042E58` | `80042E30` | Gat_rot | Bio2/prog/PL_WEP.C | n/a |
| `80042AAC` | `80042A84` | `80042F44` | `80042F1C` | Pl_water | Bio2/prog/PL_WEP.C | n/a |
| `80042C20` | `80042BF8` | `800430B8` | `80043090` | pl_mv05_pad | Bio2/prog/PL_WEP.C | n/a |
| `80042C28` | `80042C00` | `800430C0` | `80043098` | pl_mv05_w0 | Bio2/prog/PL_WEP.C | n/a |
| `80042C64` | `80042C3C` | `800430FC` | `800430D4` | pl_mv05_w0_t2 | Bio2/prog/PL_WEP.C | n/a |
| `800431F8` | `800431D0` | `80043690` | `80043668` | pl_mv05_w0_t6 | Bio2/prog/PL_WEP.C | n/a |
| `80043230` | `80043208` | `800436C8` | `800436A0` | pl_mv05_w1 | Bio2/prog/PL_WEP.C | n/a |
| `8004326C` | `80043244` | `80043704` | `800436DC` | pl_mv05_w1_t0 | Bio2/prog/PL_WEP.C | n/a |
| `8004362C` | `80043604` | `80043AC4` | `80043A9C` | pl_mv05_w1_t1 | Bio2/prog/PL_WEP.C | n/a |
| `80043908` | `800438E0` | `80043DA0` | `80043D78` | pl_mv05_w1_t2 | Bio2/prog/PL_WEP.C | n/a |
| `80043D30` | `80043D08` | `800441C8` | `800441A0` | Pl_weapon_vib | Bio2/prog/PL_WEP.C | n/a |

### Bio2/prog/PL_WEP2.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80043DF8` | `80043DD0` | `80044290` | `80044268` | pl_mv05 | Bio2/prog/PL_WEP2.C | n/a |
| `80043ECC` | `80043EA4` | `80044364` | `8004433C` | pl_w01_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `80043ED4` | `80043EAC` | `8004436C` | `80044344` | pl_w02_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `80043EFC` | `80043ED4` | `80044394` | `8004436C` | pl_w03_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `80043F24` | `80043EFC` | `800443BC` | `80044394` | pl_w04_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `80043F2C` | `80043F04` | `800443C4` | `8004439C` | pl_w05_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `80043F54` | `80043F2C` | `800443EC` | `800443C4` | pl_w06_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `80043F7C` | `80043F54` | `80044414` | `800443EC` | pl_w07_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `80043FA4` | `80043F7C` | `8004443C` | `80044414` | pl_w08_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `80043FCC` | `80043FA4` | `80044464` | `8004443C` | pl_w09_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `80043FF4` | `80043FCC` | `8004448C` | `80044464` | pl_w0a_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `8004401C` | `80043FF4` | `800444B4` | `8004448C` | pl_w0b_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `80044044` | `8004401C` | `800444DC` | `800444B4` | pl_w0c_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `800440CC` | `800440A4` | `80044564` | `8004453C` | pl_w0d_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `800440F4` | `800440CC` | `8004458C` | `80044564` | pl_w0e_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `800440FC` | `800440D4` | `80044594` | `8004456C` | pl_w0f_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `80044104` | `800440DC` | `8004459C` | `80044574` | pl_w10_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `8004410C` | `800440E4` | `800445A4` | `8004457C` | pl_w11_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `80044134` | `8004410C` | `800445CC` | `800445A4` | pl_w12_t2_init | Bio2/prog/PL_WEP2.C | n/a |
| `8004413C` | `80044114` | `800445D4` | `800445AC` | pl_w01_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `8004418C` | `80044164` | `80044624` | `800445FC` | pl_w02_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `8004429C` | `80044274` | `80044734` | `8004470C` | pl_w03_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `800443AC` | `80044384` | `80044844` | `8004481C` | pl_w04_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `800444E0` | `800444B8` | `80044978` | `80044950` | pl_w05_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `800445EC` | `800445C4` | `80044A84` | `80044A5C` | pl_w06_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `80044730` | `80044708` | `80044BC8` | `80044BA0` | pl_w07_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `80044908` | `800448E0` | `80044DA0` | `80044D78` | pl_w08_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `80044B44` | `80044B1C` | `80044FDC` | `80044FB4` | pl_w09_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `80044F44` | `80044F1C` | `800453DC` | `800453B4` | pl_w0a_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `80045090` | `80045068` | `80045528` | `80045500` | pl_w0b_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `800451DC` | `800451B4` | `80045674` | `8004564C` | pl_w0c_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `8004522C` | `80045204` | `800456C4` | `8004569C` | pl_w0d_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `8004534C` | `80045324` | `800457E4` | `800457BC` | pl_w0e_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `80045354` | `8004532C` | `800457EC` | `800457C4` | pl_w0f_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `800454A0` | `80045478` | `80045938` | `80045910` | pl_w10_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `80045588` | `80045560` | `80045A20` | `800459F8` | pl_w11_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `80045648` | `80045620` | `80045AE0` | `80045AB8` | pl_w12_t2_move | Bio2/prog/PL_WEP2.C | n/a |
| `80045850` | `80045828` | `80045CE8` | `80045CC0` | pl_mv05_w1_t3 | Bio2/prog/PL_WEP2.C | n/a |
| `800459E4` | `800459BC` | `80045E7C` | `80045E54` | pl_mv05_w1_t4 | Bio2/prog/PL_WEP2.C | n/a |
| `80045B38` | `80045B10` | `80045FD0` | `80045FA8` | pl_mv05_w1_t5 | Bio2/prog/PL_WEP2.C | n/a |
| `80045C10` | `80045BE8` | `800460A8` | `80046080` | pl_mv05_sub | Bio2/prog/PL_WEP2.C | n/a |
| `80045E78` | `80045E50` | `80046310` | `800462E8` | pl_bow_init | Bio2/prog/PL_WEP2.C | n/a |
| `800460AC` | `80046084` | `80046544` | `8004651C` | pl_bow_clr | Bio2/prog/PL_WEP2.C | n/a |
| `8004618C` | `80046164` | `80046624` | `800465FC` | Bow_Lim_dir_ck | Bio2/prog/PL_WEP2.C | n/a |
| `80046304` | `800462DC` | `8004679C` | `80046774` | pl_bow | Bio2/prog/PL_WEP2.C | n/a |
| `80046F44` | `80046F1C` | `800473DC` | `800473B4` | Goto_pro | Bio2/prog/PL_WEP2.C | n/a |
| `80046F98` | `80046F70` | `80047430` | `80047408` | Bow_3D | Bio2/prog/PL_WEP2.C | n/a |
| `80047030` | `80047008` | `800474C8` | `800474A0` | Rot_3D | Bio2/prog/PL_WEP2.C | n/a |
| `800470C0` | `80047098` | `80047558` | `80047530` | Pos_em_at_ck | Bio2/prog/PL_WEP2.C | n/a |
| `80047664` | `8004763C` | `80047AFC` | `80047AD4` | Pos_pl_at_ck | Bio2/prog/PL_WEP2.C | n/a |
| `80047858` | `80047830` | `80047CF0` | `80047CC8` | Bow_goto_parts_no | Bio2/prog/PL_WEP2.C | n/a |
| `8004799C` | `80047974` | `80047E34` | `80047E0C` | pl_mv05_w2 | Bio2/prog/PL_WEP2.C | n/a |
| `800479D8` | `800479B0` | `80047E70` | `80047E48` | pl_mv05_w2_t1 | Bio2/prog/PL_WEP2.C | n/a |
| `80047C6C` | `80047C44` | `80048104` | `800480DC` | pl_mv05_w2_t2 | Bio2/prog/PL_WEP2.C | n/a |
| `800481CC` | `800481A4` | `80048664` | `8004863C` | pl_mv05_w2_t4 | Bio2/prog/PL_WEP2.C | n/a |
| `800482D8` | `800482B0` | `80048770` | `80048748` | pl_mv05_w3 | Bio2/prog/PL_WEP2.C | n/a |
| `80048314` | `800482EC` | `800487AC` | `80048784` | pl_mv05_w3_t2 | Bio2/prog/PL_WEP2.C | n/a |
| `8004879C` | `80048774` | `80048C34` | `80048C0C` | pl_mv05_w4 | Bio2/prog/PL_WEP2.C | n/a |
| `800487D8` | `800487B0` | `80048C70` | `80048C48` | pl_mv05_w4_t2 | Bio2/prog/PL_WEP2.C | n/a |
| `80048B50` | `80048B28` | `80048FE8` | `80048FC0` | pl_mv05_w5 | Bio2/prog/PL_WEP2.C | n/a |
| `80048B8C` | `80048B64` | `80049024` | `80048FFC` | pl_mv05_w5_t2 | Bio2/prog/PL_WEP2.C | n/a |

### Bio2/prog/POLY_SUB.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80048F24` | `80048EFC` | `800493BC` | `80049394` | Poly_eff2_init | Bio2/prog/POLY_SUB.C | n/a |
| `80048FFC` | `80048FD4` | `80049494` | `8004946C` | Move_poly_eff2 | Bio2/prog/POLY_SUB.C | n/a |
| `800493A0` | `80049378` | `80049838` | `80049810` | Sort_poly_eff2 | Bio2/prog/POLY_SUB.C | n/a |
| `80049644` | `8004961C` | `80049ADC` | `80049AB4` | Poly_eff_init | Bio2/prog/POLY_SUB.C | n/a |
| `800496B8` | `80049690` | `80049B50` | `80049B28` | Set_poly_eff | Bio2/prog/POLY_SUB.C | n/a |
| `800498F4` | `800498CC` | `80049D8C` | `80049D64` | Sort_poly_eff | Bio2/prog/POLY_SUB.C | n/a |

### Bio2/prog/PSP.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80049A9C` | `80049A74` | `80049F34` | `80049F0C` | Psp_init0 | Bio2/prog/PSP.C | n/a |
| `80049AD0` | `80049AA8` | `80049F68` | `80049F40` | Psp_init1 | Bio2/prog/PSP.C | n/a |
| `80049B1C` | `80049AF4` | `80049FB4` | `80049F8C` | Psp_set | Bio2/prog/PSP.C | n/a |
| `80049CA8` | `80049C80` | `8004A140` | `8004A118` | Psp_trans | Bio2/prog/PSP.C | n/a |
| `80049DF0` | `80049DC8` | `8004A288` | `8004A260` | Psp_ctr | Bio2/prog/PSP.C | n/a |

### Bio2/prog/ROOM.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80049E48` | `80049E20` | `8004A2E0` | `8004A2B8` | Set_room | Bio2/prog/ROOM.C | n/a |
| `8004A3C0` | `8004A398` | `8004A858` | `8004A830` | Set_stage | Bio2/prog/ROOM.C | n/a |
| `8004A414` | `8004A3EC` | `8004A8AC` | `8004A884` | Replace_rdt | Bio2/prog/ROOM.C | n/a |
| `8004A694` | `8004A66C` | `8004AB2C` | `8004AB04` | Em_init_move | Bio2/prog/ROOM.C | n/a |

### Bio2/prog/ROOT_CK.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `8004A808` | `8004A7E0` | `8004ACA0` | `8004AC78` | Root_ck | Bio2/prog/ROOT_CK.C | n/a |
| `8004AA50` | `8004AA28` | `8004AEE8` | `8004AEC0` | Rnd_area | Bio2/prog/ROOT_CK.C | n/a |
| `8004AAB8` | `8004AA90` | `8004AF50` | `8004AF28` | Guide_check | Bio2/prog/ROOT_CK.C | n/a |
| `8004AB60` | `8004AB38` | `8004AFF8` | `8004AFD0` | kara_rootck2 | Bio2/prog/ROOT_CK.C | n/a |

### Bio2/prog/SABUN.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `8004B3B8` | `8004B390` | `8004B850` | `8004B828` | Sa_dat_set | Bio2/prog/SABUN.C | n/a |
| `8004B434` | `8004B40C` | `8004B8CC` | `8004B8A4` | Sa_parts_mod | Bio2/prog/SABUN.C | n/a |
| `8004B734` | `8004B70C` | `8004BBCC` | `8004BBA4` | Sa_parts_allmv2 | Bio2/prog/SABUN.C | n/a |
| `8004BAF0` | `8004BAC8` | `8004BF88` | `8004BF60` | Sa_parts_allmv | Bio2/prog/SABUN.C | n/a |
| `8004BE28` | `8004BE00` | `8004C2C0` | `8004C298` | Sa_parts_offset_allmv | Bio2/prog/SABUN.C | n/a |
| `8004BF90` | `8004BF68` | `8004C428` | `8004C400` | Sa_morph_trans | Bio2/prog/SABUN.C | n/a |

### Bio2/prog/SCA.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `8004C198` | `8004C170` | `8004C630` | `8004C608` | Sca_get_area | Bio2/prog/SCA.C | n/a |
| `8004C1BC` | `8004C194` | `8004C654` | `8004C62C` | Sca_ck_hit | Bio2/prog/SCA.C | n/a |
| `8004C658` | `8004C630` | `8004CAF0` | `8004CAC8` | Sca_ck_hit_om | Bio2/prog/SCA.C | n/a |
| `8004C858` | `8004C830` | `8004CCF0` | `8004CCC8` | Sca_hit_box2 | Bio2/prog/SCA.C | n/a |
| `8004C900` | `8004C8D8` | `8004CD98` | `8004CD70` | Sca_hit_box | Bio2/prog/SCA.C | n/a |
| `8004CA68` | `8004CA40` | `8004CF00` | `8004CED8` | Sca_hosei_box | Bio2/prog/SCA.C | n/a |
| `8004CBD0` | `8004CBA8` | `8004D068` | `8004D040` | Sca_hit_naname_a | Bio2/prog/SCA.C | n/a |
| `8004CFC8` | `8004CFA0` | `8004D460` | `8004D438` | Sca_ck_naname_a | Bio2/prog/SCA.C | n/a |
| `8004D048` | `8004D020` | `8004D4E0` | `8004D4B8` | Sca_hit_naname_b | Bio2/prog/SCA.C | n/a |
| `8004D484` | `8004D45C` | `8004D91C` | `8004D8F4` | Sca_ck_naname_b | Bio2/prog/SCA.C | n/a |
| `8004D508` | `8004D4E0` | `8004D9A0` | `8004D978` | Sca_hit_naname_c | Bio2/prog/SCA.C | n/a |
| `8004D940` | `8004D918` | `8004DDD8` | `8004DDB0` | Sca_ck_naname_c | Bio2/prog/SCA.C | n/a |
| `8004D9B4` | `8004D98C` | `8004DE4C` | `8004DE24` | Sca_hit_naname_d | Bio2/prog/SCA.C | n/a |
| `8004DDE8` | `8004DDC0` | `8004E280` | `8004E258` | Sca_ck_naname_d | Bio2/prog/SCA.C | n/a |
| `8004DE64` | `8004DE3C` | `8004E2FC` | `8004E2D4` | Sca_hit_hishi | Bio2/prog/SCA.C | n/a |
| `8004EA14` | `8004E9EC` | `8004EEAC` | `8004EE84` | Sca_ck_hishi | Bio2/prog/SCA.C | n/a |
| `8004EC50` | `8004EC28` | `8004F0E8` | `8004F0C0` | Sca_hit_circle | Bio2/prog/SCA.C | n/a |
| `8004ED84` | `8004ED5C` | `8004F21C` | `8004F1F4` | Sca_ck_circle | Bio2/prog/SCA.C | n/a |
| `8004EDF0` | `8004EDC8` | `8004F288` | `8004F260` | Sca_hit_koban_x | Bio2/prog/SCA.C | n/a |
| `8004EF0C` | `8004EEE4` | `8004F3A4` | `8004F37C` | Sca_ck_koban_x | Bio2/prog/SCA.C | n/a |
| `8004F044` | `8004F01C` | `8004F4DC` | `8004F4B4` | Sca_hit_koban_z | Bio2/prog/SCA.C | n/a |
| `8004F17C` | `8004F154` | `8004F614` | `8004F5EC` | Sca_ck_koban_z | Bio2/prog/SCA.C | n/a |
| `8004F2AC` | `8004F284` | `8004F744` | `8004F71C` | Sca_hit_slope | Bio2/prog/SCA.C | n/a |
| `8004F49C` | `8004F474` | `8004F934` | `8004F90C` | Sca_hit_stairs | Bio2/prog/SCA.C | n/a |
| `8004F6F8` | `8004F6D0` | `8004FB90` | `8004FB68` | Sca_hit_curve | Bio2/prog/SCA.C | n/a |
| `8004F8B8` | `8004F890` | `8004FD50` | `8004FD28` | Sca_get_slope_high | Bio2/prog/SCA.C | n/a |
| `8004FA28` | `8004FA00` | `8004FEC0` | `8004FE98` | Sca_get_stairs_high | Bio2/prog/SCA.C | n/a |
| `8004FB38` | `8004FB10` | `8004FFD0` | `8004FFA8` | Sca_get_curve_high | Bio2/prog/SCA.C | n/a |
| `8004FBA0` | `8004FB78` | `80050038` | `80050010` | Sca_get_ground | Bio2/prog/SCA.C | n/a |
| `80050110` | `800500E8` | `800505A8` | `80050580` | Sca_get_dir | Bio2/prog/SCA.C | n/a |
| `800501BC` | `80050194` | `80050654` | `8005062C` | Sca_get_dir_super | Bio2/prog/SCA.C | n/a |
| `800503BC` | `80050394` | `80050854` | `8005082C` | Sca_get_dir_super_tmp | Bio2/prog/SCA.C | n/a |
| `80050454` | `8005042C` | `800508EC` | `800508C4` | Get_axis | Bio2/prog/SCA.C | n/a |
| `800504DC` | `800504B4` | `80050974` | `8005094C` | Get_axis2 | Bio2/prog/SCA.C | n/a |
| `8005057C` | `80050554` | `80050A14` | `800509EC` | Sca_get_pos | Bio2/prog/SCA.C | n/a |
| `800505FC` | `800505D4` | `80050A94` | `80050A6C` | Sca_get_pos_super | Bio2/prog/SCA.C | n/a |
| `8005075C` | `80050734` | `80050BF4` | `80050BCC` | Sca_get_pos_super_tmp | Bio2/prog/SCA.C | n/a |
| `80050858` | `80050830` | `80050CF0` | `80050CC8` | Sca_ck_line | Bio2/prog/SCA.C | n/a |
| `80050F80` | `80050F58` | `80051418` | `800513F0` | Sca_get_high | Bio2/prog/SCA.C | n/a |
| `80050FC8` | `80050FA0` | `80051460` | `80051438` | Sca_get_low | Bio2/prog/SCA.C | n/a |
| `80050FF4` | `80050FCC` | `8005148C` | `80051464` | Sca_search | Bio2/prog/SCA.C | n/a |

### Bio2/prog/SCE_AT.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80051088` | `80051060` | `80051520` | `800514F8` | Sce_at_check | Bio2/prog/SCE_AT.C | n/a |
| `800514EC` | `800514C4` | `80051984` | `8005195C` | Nothing | Bio2/prog/SCE_AT.C | n/a |
| `80051514` | `800514EC` | `800519AC` | `80051984` | Sce_Door | Bio2/prog/SCE_AT.C | n/a |
| `80051718` | `800516F0` | `80051BB0` | `80051B88` | Key_lost | Bio2/prog/SCE_AT.C | n/a |
| `80051884` | `8005185C` | `80051D1C` | `80051CF4` | Sce_Item | Bio2/prog/SCE_AT.C | n/a |
| `80051940` | `80051918` | `80051DD8` | `80051DB0` | Sce_Normal | Bio2/prog/SCE_AT.C | n/a |
| `80051948` | `80051920` | `80051DE0` | `80051DB8` | Sce_Message | Bio2/prog/SCE_AT.C | n/a |
| `80051980` | `80051958` | `80051E18` | `80051DF0` | Sce_Event | Bio2/prog/SCE_AT.C | n/a |
| `800519C0` | `80051998` | `80051E58` | `80051E30` | Sce_Flg_chg | Bio2/prog/SCE_AT.C | n/a |
| `80051A2C` | `80051A04` | `80051EC4` | `80051E9C` | Sce_Water | Bio2/prog/SCE_AT.C | n/a |
| `80051A48` | `80051A20` | `80051EE0` | `80051EB8` | Sce_Move | Bio2/prog/SCE_AT.C | n/a |
| `80051AB0` | `80051A88` | `80051F48` | `80051F20` | Sce_Save | Bio2/prog/SCE_AT.C | n/a |
| `80051B04` | `80051ADC` | `80051F9C` | `80051F74` | Save_entrance | Bio2/prog/SCE_AT.C | n/a |
| `80051C20` | `80051BF8` | `800520B8` | `80052090` | Sce_Itembox | Bio2/prog/SCE_AT.C | n/a |
| `80051C64` | `80051C3C` | `800520FC` | `800520D4` | Item_box_entrance | Bio2/prog/SCE_AT.C | n/a |
| `80051E74` | `80051E4C` | `8005230C` | `800522E4` | Sce_Damage | Bio2/prog/SCE_AT.C | n/a |
| `80052004` | `80051FDC` | `8005249C` | `80052474` | Sce_Status | Bio2/prog/SCE_AT.C | n/a |
| `80052044` | `8005201C` | `800524DC` | `800524B4` | Sce_Hikidashi | Bio2/prog/SCE_AT.C | n/a |
| `800522CC` | `800522A4` | `80052764` | `8005273C` | Hikidashi_entrance | Bio2/prog/SCE_AT.C | n/a |
| `80052620` | `800525F8` | `80052AB8` | `80052A90` | Sce_Windows | Bio2/prog/SCE_AT.C | n/a |
| `8005264C` | `80052624` | `80052AE4` | `80052ABC` | Sce_at | Bio2/prog/SCE_AT.C | n/a |
| `800527B4` | `8005278C` | `80052C4C` | `80052C24` | Water_ck | Bio2/prog/SCE_AT.C | n/a |
| `800528E8` | `800528C0` | `80052D80` | `80052D58` | Floor_check | Bio2/prog/SCE_AT.C | n/a |

### Bio2/prog/SCE0.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `800529B4` | `8005298C` | `80052E4C` | `80052E24` | Sce_test_init | Bio2/prog/SCE0.C | n/a |
| `800529FC` | `800529D4` | `80052E94` | `80052E6C` | Sce_rnd_item_set | Bio2/prog/SCE0.C | n/a |
| `80052AF4` | `80052ACC` | `80052F8C` | `80052F64` | Em_kind_search | Bio2/prog/SCE0.C | n/a |
| `80052B38` | `80052B10` | `80052FD0` | `80052FA8` | Sce_se_set | Bio2/prog/SCE0.C | n/a |
| `80052CA0` | `80052C78` | `80053138` | `80053110` | Sce_rnd_set | Bio2/prog/SCE0.C | n/a |
| `80052D14` | `80052CEC` | `800531AC` | `80053184` | Sce_model_init | Bio2/prog/SCE0.C | n/a |
| `80052E20` | `80052DF8` | `800532B8` | `80053290` | Sce_work_clr | Bio2/prog/SCE0.C | n/a |
| `80052E7C` | `80052E54` | `80053314` | `800532EC` | Sce_work_clr_at | Bio2/prog/SCE0.C | n/a |
| `80052F3C` | `80052F14` | `800533D4` | `800533AC` | Sce_work_clr_set | Bio2/prog/SCE0.C | n/a |
| `800530C0` | `80053098` | `80053558` | `80053530` | Sce_aot_init | Bio2/prog/SCE0.C | n/a |
| `800530EC` | `800530C4` | `80053584` | `8005355C` | Event_init | Bio2/prog/SCE0.C | n/a |
| `80053138` | `80053110` | `800535D0` | `800535A8` | Event_exec | Bio2/prog/SCE0.C | n/a |
| `80053244` | `8005321C` | `800536DC` | `800536B4` | Sce_col_chg_init | Bio2/prog/SCE0.C | n/a |
| `800532D8` | `800532B0` | `80053770` | `80053748` | Sce_mirror_init | Bio2/prog/SCE0.C | n/a |
| `80053394` | `8005336C` | `8005382C` | `80053804` | Sce_kirakira_set | Bio2/prog/SCE0.C | n/a |
| `80053470` | `80053448` | `80053908` | `800538E0` | Sce_fade_chk | Bio2/prog/SCE0.C | n/a |
| `800534C4` | `8005349C` | `8005395C` | `80053934` | Stage_room_to_mapno | Bio2/prog/SCE0.C | n/a |
| `80053528` | `80053500` | `800539C0` | `80053998` | Sce_scheduler_set | Bio2/prog/SCE0.C | n/a |
| `80053644` | `8005361C` | `80053ADC` | `80053AB4` | Sce_scheduler | Bio2/prog/SCE0.C | n/a |
| `800536C4` | `8005369C` | `80053B5C` | `80053B34` | Sce_scheduler_main | Bio2/prog/SCE0.C | n/a |

### Bio2/prog/SCE1.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `800537CC` | `800537A4` | `80053C64` | `80053C3C` | Break_point | Bio2/prog/SCE1.C | n/a |
| `800537E4` | `800537BC` | `80053C7C` | `80053C54` | Nop | Bio2/prog/SCE1.C | n/a |
| `800537FC` | `800537D4` | `80053C94` | `80053C6C` | Evt_end | Bio2/prog/SCE1.C | n/a |
| `80053860` | `80053838` | `80053CF8` | `80053CD0` | Evt_next | Bio2/prog/SCE1.C | n/a |
| `80053878` | `80053850` | `80053D10` | `80053CE8` | Evt_chain | Bio2/prog/SCE1.C | n/a |
| `800538A4` | `8005387C` | `80053D3C` | `80053D14` | Evt_exec | Bio2/prog/SCE1.C | n/a |
| `800538DC` | `800538B4` | `80053D74` | `80053D4C` | Evt_kill | Bio2/prog/SCE1.C | n/a |
| `80053924` | `800538FC` | `80053DBC` | `80053D94` | Ifel_ck | Bio2/prog/SCE1.C | n/a |
| `80053964` | `8005393C` | `80053DFC` | `80053DD4` | Else_ck | Bio2/prog/SCE1.C | n/a |
| `800539A0` | `80053978` | `80053E38` | `80053E10` | Endif | Bio2/prog/SCE1.C | n/a |
| `800539DC` | `800539B4` | `80053E74` | `80053E4C` | Sleep | Bio2/prog/SCE1.C | n/a |
| `80053A24` | `800539FC` | `80053EBC` | `80053E94` | Sleeping | Bio2/prog/SCE1.C | n/a |
| `80053A8C` | `80053A64` | `80053F24` | `80053EFC` | Wsleep | Bio2/prog/SCE1.C | n/a |
| `80053AC0` | `80053A98` | `80053F58` | `80053F30` | Wsleeping | Bio2/prog/SCE1.C | n/a |
| `80053B1C` | `80053AF4` | `80053FB4` | `80053F8C` | For | Bio2/prog/SCE1.C | n/a |
| `80053BD4` | `80053BAC` | `8005406C` | `80054044` | For2 | Bio2/prog/SCE1.C | n/a |
| `80053CBC` | `80053C94` | `80054154` | `8005412C` | Next | Bio2/prog/SCE1.C | n/a |
| `80053D3C` | `80053D14` | `800541D4` | `800541AC` | While | Bio2/prog/SCE1.C | n/a |
| `80053E0C` | `80053DE4` | `800542A4` | `8005427C` | Ewhile | Bio2/prog/SCE1.C | n/a |
| `80053E50` | `80053E28` | `800542E8` | `800542C0` | Do | Bio2/prog/SCE1.C | n/a |
| `80053EC4` | `80053E9C` | `8005435C` | `80054334` | Edwhile | Bio2/prog/SCE1.C | n/a |
| `80053F50` | `80053F28` | `800543E8` | `800543C0` | While_main | Bio2/prog/SCE1.C | n/a |
| `80054020` | `80053FF8` | `800544B8` | `80054490` | Switch | Bio2/prog/SCE1.C | n/a |
| `800540F8` | `800540D0` | `80054590` | `80054568` | Case | Bio2/prog/SCE1.C | n/a |
| `80054110` | `800540E8` | `800545A8` | `80054580` | Default | Bio2/prog/SCE1.C | n/a |
| `80054128` | `80054100` | `800545C0` | `80054598` | Eswitch | Bio2/prog/SCE1.C | n/a |
| `8005415C` | `80054134` | `800545F4` | `800545CC` | Goto | Bio2/prog/SCE1.C | n/a |
| `800541A8` | `80054180` | `80054640` | `80054618` | Gosub | Bio2/prog/SCE1.C | n/a |
| `80054210` | `800541E8` | `800546A8` | `80054680` | Return | Bio2/prog/SCE1.C | n/a |
| `80054268` | `80054240` | `80054700` | `800546D8` | Break | Bio2/prog/SCE1.C | n/a |
| `800542B4` | `8005428C` | `8005474C` | `80054724` | Work_copy | Bio2/prog/SCE1.C | n/a |
| `80054310` | `800542E8` | `800547A8` | `80054780` | Rbj_reset | Bio2/prog/SCE1.C | n/a |
| `80054354` | `8005432C` | `800547EC` | `800547C4` | Ck | Bio2/prog/SCE1.C | n/a |
| `800543B4` | `8005438C` | `8005484C` | `80054824` | Set | Bio2/prog/SCE1.C | n/a |
| `80054474` | `8005444C` | `8005490C` | `800548E4` | Cmp | Bio2/prog/SCE1.C | n/a |
| `8005451C` | `800544F4` | `800549B4` | `8005498C` | Save | Bio2/prog/SCE1.C | n/a |
| `8005454C` | `80054524` | `800549E4` | `800549BC` | Copy | Bio2/prog/SCE1.C | n/a |
| `8005458C` | `80054564` | `80054A24` | `800549FC` | Calc | Bio2/prog/SCE1.C | n/a |
| `800545D8` | `800545B0` | `80054A70` | `80054A48` | Calc2 | Bio2/prog/SCE1.C | n/a |
| `80054634` | `8005460C` | `80054ACC` | `80054AA4` | Calc_branch | Bio2/prog/SCE1.C | n/a |
| `80054760` | `80054738` | `80054BF8` | `80054BD0` | Sce_rnd | Bio2/prog/SCE1.C | n/a |
| `8005478C` | `80054764` | `80054C24` | `80054BFC` | Cut_chg | Bio2/prog/SCE1.C | n/a |
| `8005481C` | `800547F4` | `80054CB4` | `80054C8C` | Cut_old | Bio2/prog/SCE1.C | n/a |
| `80054884` | `8005485C` | `80054D1C` | `80054CF4` | Cut_chg_main | Bio2/prog/SCE1.C | n/a |
| `800548C8` | `800548A0` | `80054D60` | `80054D38` | Cut_auto | Bio2/prog/SCE1.C | n/a |
| `80054930` | `80054908` | `80054DC8` | `80054DA0` | Cut_replace | Bio2/prog/SCE1.C | n/a |
| `80054A14` | `800549EC` | `80054EAC` | `80054E84` | Cut_be_set | Bio2/prog/SCE1.C | n/a |
| `80054A8C` | `80054A64` | `80054F24` | `80054EFC` | Message_on | Bio2/prog/SCE1.C | n/a |
| `80054AF4` | `80054ACC` | `80054F8C` | `80054F64` | Aot_set | Bio2/prog/SCE1.C | n/a |
| `80054B60` | `80054B38` | `80054FF8` | `80054FD0` | Aot_set_4p | Bio2/prog/SCE1.C | n/a |
| `80054BE4` | `80054BBC` | `8005507C` | `80055054` | Door_aot_set | Bio2/prog/SCE1.C | n/a |
| `80054C50` | `80054C28` | `800550E8` | `800550C0` | Door_aot_set_4p | Bio2/prog/SCE1.C | n/a |
| `80054CD4` | `80054CAC` | `8005516C` | `80055144` | Item_aot_set | Bio2/prog/SCE1.C | n/a |
| `80054E14` | `80054DEC` | `800552AC` | `80055284` | Item_aot_set2 | Bio2/prog/SCE1.C | n/a |
| `80055008` | `80054FE0` | `800554A0` | `80055478` | Item_aot_set_4p | Bio2/prog/SCE1.C | n/a |
| `80055154` | `8005512C` | `800555EC` | `800555C4` | Aot_reset | Bio2/prog/SCE1.C | n/a |
| `800551C8` | `800551A0` | `80055660` | `80055638` | Aot_on | Bio2/prog/SCE1.C | n/a |
| `80055260` | `80055238` | `800556F8` | `800556D0` | Obj_model_set | Bio2/prog/SCE1.C | n/a |
| `8005550C` | `800554E4` | `800559A4` | `8005597C` | Super_set | Bio2/prog/SCE1.C | n/a |
| `80055680` | `80055658` | `80055B18` | `80055AF0` | Super_on | Bio2/prog/SCE1.C | n/a |
| `800558B0` | `80055888` | `80055D48` | `80055D20` | Super_reset | Bio2/prog/SCE1.C | n/a |
| `80055904` | `800558DC` | `80055D9C` | `80055D74` | Work_set | Bio2/prog/SCE1.C | n/a |
| `800559D0` | `800559A8` | `80055E68` | `80055E40` | Parts_set | Bio2/prog/SCE1.C | n/a |
| `80055A84` | `80055A5C` | `80055F1C` | `80055EF4` | Speed_set | Bio2/prog/SCE1.C | n/a |
| `80055AB0` | `80055A88` | `80055F48` | `80055F20` | Add_speed | Bio2/prog/SCE1.C | n/a |
| `80055B2C` | `80055B04` | `80055FC4` | `80055F9C` | Add_aspeed | Bio2/prog/SCE1.C | n/a |
| `80055BA0` | `80055B78` | `80056038` | `80056010` | Pos_set | Bio2/prog/SCE1.C | n/a |
| `80055BD0` | `80055BA8` | `80056068` | `80056040` | Dir_set | Bio2/prog/SCE1.C | n/a |
| `80055C00` | `80055BD8` | `80056098` | `80056070` | Member_set | Bio2/prog/SCE1.C | n/a |
| `80055C50` | `80055C28` | `800560E8` | `800560C0` | Member_set2 | Bio2/prog/SCE1.C | n/a |
| `80055CB0` | `80055C88` | `80056148` | `80056120` | Member_set_branch | Bio2/prog/SCE1.C | n/a |
| `80055E38` | `80055E10` | `800562D0` | `800562A8` | Member_copy | Bio2/prog/SCE1.C | n/a |
| `80055E8C` | `80055E64` | `80056324` | `800562FC` | Member_cmp | Bio2/prog/SCE1.C | n/a |
| `80055F50` | `80055F28` | `800563E8` | `800563C0` | Load_member_branch | Bio2/prog/SCE1.C | n/a |
| `80056188` | `80056160` | `80056620` | `800565F8` | Member_calc | Bio2/prog/SCE1.C | n/a |
| `800561F4` | `800561CC` | `8005668C` | `80056664` | Member_calc2 | Bio2/prog/SCE1.C | n/a |
| `80056264` | `8005623C` | `800566FC` | `800566D4` | Load_member_addr_branch | Bio2/prog/SCE1.C | n/a |
| `800563E8` | `800563C0` | `80056880` | `80056858` | Dir_ck | Bio2/prog/SCE1.C | n/a |

### Bio2/prog/SCE2.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80056428` | `80056400` | `800568C0` | `80056898` | Se_on | Bio2/prog/SCE2.C | n/a |
| `8005655C` | `80056534` | `800569F4` | `800569CC` | Sca_id_set | Bio2/prog/SCE2.C | n/a |
| `800565A4` | `8005657C` | `80056A3C` | `80056A14` | Sce_espr_on | Bio2/prog/SCE2.C | n/a |
| `80056644` | `8005661C` | `80056ADC` | `80056AB4` | Sce_espr_on2 | Bio2/prog/SCE2.C | n/a |
| `800566F0` | `800566C8` | `80056B88` | `80056B60` | Sce_espr3d_on | Bio2/prog/SCE2.C | n/a |
| `800567B4` | `8005678C` | `80056C4C` | `80056C24` | Sce_espr3d_on2 | Bio2/prog/SCE2.C | n/a |
| `80056884` | `8005685C` | `80056D1C` | `80056CF4` | Sce_espr_kill | Bio2/prog/SCE2.C | n/a |
| `800568E8` | `800568C0` | `80056D80` | `80056D58` | Sce_espr_kill2 | Bio2/prog/SCE2.C | n/a |
| `80056930` | `80056908` | `80056DC8` | `80056DA0` | Sce_espr_task | Bio2/prog/SCE2.C | n/a |
| `800569D4` | `800569AC` | `80056E6C` | `80056E44` | Sce_espr_control | Bio2/prog/SCE2.C | n/a |
| `80056A38` | `80056A10` | `80056ED0` | `80056EA8` | Get_matrix | Bio2/prog/SCE2.C | n/a |
| `80056B8C` | `80056B64` | `80057024` | `80056FFC` | Plc_motion | Bio2/prog/SCE2.C | n/a |
| `80056BD8` | `80056BB0` | `80057070` | `80057048` | Plc_dest | Bio2/prog/SCE2.C | n/a |
| `80056DC0` | `80056D98` | `80057258` | `80057230` | Plc_gun | Bio2/prog/SCE2.C | n/a |
| `80056DF8` | `80056DD0` | `80057290` | `80057268` | Plc_gun_eff | Bio2/prog/SCE2.C | n/a |
| `80056E5C` | `80056E34` | `800572F4` | `800572CC` | Plc_neck | Bio2/prog/SCE2.C | n/a |
| `80056F9C` | `80056F74` | `80057434` | `8005740C` | Plc_ret | Bio2/prog/SCE2.C | n/a |
| `80056FF0` | `80056FC8` | `80057488` | `80057460` | Plc_stop | Bio2/prog/SCE2.C | n/a |
| `80057038` | `80057010` | `800574D0` | `800574A8` | Plc_flg | Bio2/prog/SCE2.C | n/a |
| `800570BC` | `80057094` | `80057554` | `8005752C` | Plc_rot | Bio2/prog/SCE2.C | n/a |
| `80057120` | `800570F8` | `800575B8` | `80057590` | Plc_cnt | Bio2/prog/SCE2.C | n/a |
| `8005714C` | `80057124` | `800575E4` | `800575BC` | Sce_em_set | Bio2/prog/SCE2.C | n/a |
| `80057714` | `800576EC` | `80057BAC` | `80057B84` | Sce_em_set2 | Bio2/prog/SCE2.C | n/a |
| `80057DA8` | `80057D80` | `80058240` | `80058218` | Sce_key_ck | Bio2/prog/SCE2.C | n/a |
| `80057DE4` | `80057DBC` | `8005827C` | `80058254` | Sce_trg_ck | Bio2/prog/SCE2.C | n/a |
| `80057E20` | `80057DF8` | `800582B8` | `80058290` | Sce_bgm_control | Bio2/prog/SCE2.C | n/a |
| `80057E98` | `80057E70` | `80058330` | `80058308` | Sce_bgmtbl_set | Bio2/prog/SCE2.C | n/a |
| `80057EF0` | `80057EC8` | `80058388` | `80058360` | Sce_fade_set | Bio2/prog/SCE2.C | n/a |
| `80057FD8` | `80057FB0` | `80058470` | `80058448` | Sce_fade_adjust | Bio2/prog/SCE2.C | n/a |
| `80058028` | `80058000` | `800584C0` | `80058498` | Xa_on | Bio2/prog/SCE2.C | n/a |
| `80058090` | `80058068` | `80058528` | `80058500` | Xa_vol | Bio2/prog/SCE2.C | n/a |
| `800580CC` | `800580A4` | `80058564` | `8005853C` | Se_vol | Bio2/prog/SCE2.C | n/a |
| `80058164` | `8005813C` | `800585FC` | `800585D4` | Sce_shake_on | Bio2/prog/SCE2.C | n/a |
| `80058214` | `800581EC` | `800586AC` | `80058684` | Sce_line_start | Bio2/prog/SCE2.C | n/a |
| `80058260` | `80058238` | `800586F8` | `800586D0` | Sce_line_main | Bio2/prog/SCE2.C | n/a |
| `800582B8` | `80058290` | `80058750` | `80058728` | Sce_line_end | Bio2/prog/SCE2.C | n/a |
| `800582F0` | `800582C8` | `80058788` | `80058760` | Mizu_div_set | Bio2/prog/SCE2.C | n/a |
| `800584F0` | `800584C8` | `80058988` | `80058960` | Keep_Item_ck | Bio2/prog/SCE2.C | n/a |
| `80058528` | `80058500` | `800589C0` | `80058998` | Sce_Item_cmp | Bio2/prog/SCE2.C | n/a |
| `800585E4` | `800585BC` | `80058A7C` | `80058A54` | Sce_Item_lost | Bio2/prog/SCE2.C | n/a |
| `80058660` | `80058638` | `80058AF8` | `80058AD0` | Sce_Item_lost2 | Bio2/prog/SCE2.C | n/a |
| `80058704` | `800586DC` | `80058B9C` | `80058B74` | Weapon_chg | Bio2/prog/SCE2.C | n/a |
| `800587B8` | `80058790` | `80058C50` | `80058C28` | Sce_Item_get | Bio2/prog/SCE2.C | n/a |
| `80058898` | `80058870` | `80058D30` | `80058D08` | Kage_set | Bio2/prog/SCE2.C | n/a |
| `800589D4` | `800589AC` | `80058E6C` | `80058E44` | Light_pos_set | Bio2/prog/SCE2.C | n/a |
| `80058A8C` | `80058A64` | `80058F24` | `80058EFC` | Light_kido_set | Bio2/prog/SCE2.C | n/a |
| `80058AD8` | `80058AB0` | `80058F70` | `80058F48` | Light_color_set | Bio2/prog/SCE2.C | n/a |
| `80058B40` | `80058B18` | `80058FD8` | `80058FB0` | Light_pos_set2 | Bio2/prog/SCE2.C | n/a |
| `80058BFC` | `80058BD4` | `80059094` | `8005906C` | Light_kido_set2 | Bio2/prog/SCE2.C | n/a |
| `80058C4C` | `80058C24` | `800590E4` | `800590BC` | Light_color_set2 | Bio2/prog/SCE2.C | n/a |
| `80058CB8` | `80058C90` | `80059150` | `80059128` | Sce_scr_move | Bio2/prog/SCE2.C | n/a |
| `80058CE4` | `80058CBC` | `8005917C` | `80059154` | Flr_set | Bio2/prog/SCE2.C | n/a |
| `80058D64` | `80058D3C` | `800591FC` | `800591D4` | Movie_on | Bio2/prog/SCE2.C | n/a |
| `80058DAC` | `80058D84` | `80059244` | `8005921C` | Splc_ret | Bio2/prog/SCE2.C | n/a |
| `80058E48` | `80058E20` | `800592E0` | `800592B8` | Splc_sce | Bio2/prog/SCE2.C | n/a |
| `80058EB0` | `80058E88` | `80059348` | `80059320` | Evt_next2 | Bio2/prog/SCE2.C | n/a |
| `80058EF8` | `80058ED0` | `80059390` | `80059368` | Mirror_set | Bio2/prog/SCE2.C | n/a |
| `80058F78` | `80058F50` | `80059410` | `800593E8` | Sce_parts_bomb | Bio2/prog/SCE2.C | n/a |
| `80059030` | `80059008` | `800594C8` | `800594A0` | Sce_parts_down | Bio2/prog/SCE2.C | n/a |
| `800590E0` | `800590B8` | `80059578` | `80059550` | Col_chg_set | Bio2/prog/SCE2.C | n/a |
| `8005918C` | `80059164` | `80059624` | `800595FC` | Plc_heal | Bio2/prog/SCE2.C | n/a |
| `800591C4` | `8005919C` | `8005965C` | `80059634` | St_map_hint | Bio2/prog/SCE2.C | n/a |
| `8005922C` | `80059204` | `800596C4` | `8005969C` | Sce_em_pos_ck | Bio2/prog/SCE2.C | n/a |
| `800592F8` | `800592D0` | `80059790` | `80059768` | Poison_ck | Bio2/prog/SCE2.C | n/a |
| `80059318` | `800592F0` | `800597B0` | `80059788` | Poison_clr | Bio2/prog/SCE2.C | n/a |
| `80059348` | `80059320` | `800597E0` | `800597B8` | Vib_set0 | Bio2/prog/SCE2.C | n/a |
| `80059394` | `8005936C` | `8005982C` | `80059804` | Vib_set1 | Bio2/prog/SCE2.C | n/a |
| `800593E4` | `800593BC` | `8005987C` | `80059854` | Vib_fade_set | Bio2/prog/SCE2.C | n/a |

### Bio2/prog/SND.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80059438` | `80059410` | `800598D0` | `800598A8` | Snd_sys_init | Bio2/prog/SND.C | n/a |
| `800594C8` | `800594A0` | `80059960` | `80059938` | Snd_vab_close | Bio2/prog/SND.C | n/a |
| `80059514` | `800594EC` | `800599AC` | `80059984` | Snd_sys_init2 | Bio2/prog/SND.C | n/a |
| `80059634` | `8005960C` | `80059ACC` | `80059AA4` | Snd_sys_Allvoff | Bio2/prog/SND.C | n/a |
| `80059654` | `8005962C` | `80059AEC` | `80059AC4` | Snd_sys_init_sub | Bio2/prog/SND.C | n/a |
| `800597A4` | `8005977C` | `80059C34` | `80059C14` | Snd_key_off_all | Bio2/prog/SND.C | n/a |
| `800598A8` | `80059880` | `80059D38` | `80059D18` | Snd_sys_init_sub2 | Bio2/prog/SND.C | n/a |
| `8005990C` | `800598E4` | `80059D9C` | `80059D7C` | Snd_sys_start | Bio2/prog/SND.C | n/a |
| `8005998C` | `80059964` | `80059E1C` | `80059DFC` | Snd_sys_stereo | Bio2/prog/SND.C | n/a |
| `80059A00` | `800599D8` | `80059E90` | `80059E70` | Snd_sys_core_set | Bio2/prog/SND.C | n/a |
| `80059C74` | `80059C4C` | `8005A0D8` | `8005A0D4` | Snd_sys_arms_set | Bio2/prog/SND.C | n/a |
| `80059E54` | `80059E2C` | `8005A29C` | `8005A2B4` | Snd_sys_room_set | Bio2/prog/SND.C | n/a |
| `8005A09C` | `8005A074` | `8005A4B8` | `8005A4EC` | Snd_sys_enem_set | Bio2/prog/SND.C | n/a |
| `8005A338` | `8005A310` | `8005A738` | `8005A788` | Snd_sys_pset | Bio2/prog/SND.C | n/a |
| `8005A414` | `8005A3EC` | `8005A814` | `8005A864` | Snd_bgm_data | Bio2/prog/SND.C | n/a |
| `8005A444` | `8005A41C` | `8005A844` | `8005A894` | Snd_bgm_set | Bio2/prog/SND.C | n/a |
| `8005A714` | `8005A6EC` | `8005AB14` | `8005AB64` | Snd_bgm_ck | Bio2/prog/SND.C | n/a |
| `8005A888` | `8005A860` | `8005AC88` | `8005ACD8` | Snd_bgm_play_ck | Bio2/prog/SND.C | n/a |
| `8005A97C` | `8005A954` | `8005AD7C` | `8005ADCC` | Snd_bgm_main | Bio2/prog/SND.C | n/a |
| `8005AE50` | `8005AE28` | `8005B22C` | `8005B290` | Snd_bgm_sub | Bio2/prog/SND.C | n/a |
| `8005B2E4` | `8005B2BC` | `8005B69C` | `8005B714` | Snd_bgm_fade_ON | Bio2/prog/SND.C | n/a |
| `8005B6F0` | `8005B6C8` | `8005BAA8` | `8005BB20` | Snd_bgm_ctr | Bio2/prog/SND.C | n/a |
| `8005B9F4` | `8005B9CC` | `8005BDAC` | `8005BE24` | Snd_bgm_tbl_set | Bio2/prog/SND.C | n/a |
| `8005BA28` | `8005BA00` | `8005BDE0` | `8005BE58` | Snd_se_stad | Bio2/prog/SND.C | n/a |
| `8005BD6C` | `8005BD44` | `8005C124` | `8005C19C` | Snd_se_enem | Bio2/prog/SND.C | n/a |
| `8005C040` | `8005C018` | `8005C3F8` | `8005C470` | Snd_se_walk | Bio2/prog/SND.C | n/a |
| `8005C5E4` | `8005C5BC` | `8005C99C` | `8005CA14` | Snd_se_call | Bio2/prog/SND.C | n/a |
| `8005C92C` | `8005C904` | `8005CCE4` | `8005CD5C` | Snd_se_pri_ck | Bio2/prog/SND.C | n/a |
| `8005C970` | `8005C948` | `8005CD28` | `8005CDA0` | Snd_se_3D | Bio2/prog/SND.C | n/a |
| `8005CDA4` | `8005CD7C` | `8005D15C` | `8005D1D4` | Snd_se_dir_ck | Bio2/prog/SND.C | n/a |
| `8005CE30` | `8005CE08` | - | - | Snd_bgm_pause | Bio2/prog/SND.C | n/a |
| `8005CF70` | `8005CF48` | - | - | Snd_cd_watchdog | Bio2/prog/SND.C | n/a |

### Bio2/prog/SPL.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `8005CFC8` | `8005CFA0` | `8005D1E8` | `8005D260` | Spl | Bio2/prog/SPL.C | n/a |
| `8005E41C` | `8005E3F4` | `8005E63C` | `8005E6B4` | Spl_set | Bio2/prog/SPL.C | n/a |

### Bio2/prog/SPL_AUTO.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80060374` | `8006034C` | `80060594` | `8006060C` | Spl_Root_ck_sys | Bio2/prog/SPL_AUTO.C | n/a |
| `800605AC` | `80060584` | `800607CC` | `80060844` | Spl_Auto | Bio2/prog/SPL_AUTO.C | n/a |
| `80060648` | `80060620` | `80060868` | `800608E0` | Aida | Bio2/prog/SPL_AUTO.C | n/a |
| `80062E98` | `80062E70` | `800630B8` | `80063130` | Aida_mv07 | Bio2/prog/SPL_AUTO.C | n/a |
| `8006316C` | `80063144` | `8006338C` | `80063404` | Aida_mv08 | Bio2/prog/SPL_AUTO.C | n/a |
| `80063524` | `800634FC` | `80063744` | `800637BC` | Aida_mv09 | Bio2/prog/SPL_AUTO.C | n/a |
| `80064FA8` | `80064F80` | `800651C8` | `80065240` | Spl_dm00 | Bio2/prog/SPL_AUTO.C | n/a |
| `800650A8` | `80065080` | `800652C8` | `80065340` | Spl_dm01 | Bio2/prog/SPL_AUTO.C | n/a |
| `800651F0` | `800651C8` | `80065410` | `80065488` | Spl_die00 | Bio2/prog/SPL_AUTO.C | n/a |
| `800652FC` | `800652D4` | `8006551C` | `80065594` | Aida_before | Bio2/prog/SPL_AUTO.C | n/a |
| `8006531C` | `800652F4` | `8006553C` | `800655B4` | Aida_after | Bio2/prog/SPL_AUTO.C | n/a |
| `80065324` | `800652FC` | `80065544` | `800655BC` | Spl_soba_pos_set | Bio2/prog/SPL_AUTO.C | n/a |
| `80065518` | `800654F0` | `80065738` | `800657B0` | Spl_enemy_ck | Bio2/prog/SPL_AUTO.C | n/a |
| `80065890` | `80065868` | `80065AB0` | `80065B28` | Spl_em_pos_ck | Bio2/prog/SPL_AUTO.C | n/a |
| `80065A0C` | `800659E4` | `80065C2C` | `80065CA4` | Spl_em_cdir_ck | Bio2/prog/SPL_AUTO.C | n/a |
| `80065B18` | `80065AF0` | `80065D38` | `80065DB0` | Spl_pllock_get | Bio2/prog/SPL_AUTO.C | n/a |
| `80065B9C` | `80065B74` | `80065DBC` | `80065E34` | Spl_life_down | Bio2/prog/SPL_AUTO.C | n/a |

### Bio2/prog/SPL_SCE.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80065C88` | `80065C60` | `80065EA8` | `80065F20` | Spl_Scenario | Bio2/prog/SPL_SCE.C | n/a |

### Bio2/prog/SPL_SP.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80067004` | `80066FDC` | `80067224` | `8006729C` | Spl_Sp_Move | Bio2/prog/SPL_SP.C | n/a |

### Bio2/prog/STATUS.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80068068` | `80068040` | `80068288` | `80068300` | Status_init | Bio2/prog/STATUS.C | n/a |
| `80068484` | `8006845C` | `800686A4` | `8006871C` | Status_init_m | Bio2/prog/STATUS.C | n/a |
| `800689BC` | `800689D8` | `80068BBC` | `80068C78` | Status | Bio2/prog/STATUS.C | n/a |
| `80068CD4` | `80068CD4` | `80068ED4` | `80068F74` | St_exit | Bio2/prog/STATUS.C | n/a |
| `80068F08` | `80068F08` | `80069108` | `800691A8` | St_fade_out_set | Bio2/prog/STATUS.C | n/a |
| `80068F40` | `80068F40` | `80069140` | `800691E0` | St_fade_out_wait | Bio2/prog/STATUS.C | n/a |
| `80068F9C` | `80068F9C` | `8006919C` | `8006923C` | St_chenge_pl | Bio2/prog/STATUS.C | n/a |
| `80069210` | `80069210` | `80069410` | `800694B0` | pl_tim_load | Bio2/prog/STATUS.C | n/a |
| `800692DC` | `800692DC` | `800694DC` | `8006957C` | St_file_set | Bio2/prog/STATUS.C | n/a |
| `8006931C` | `8006931C` | `8006951C` | `800695BC` | St_room_set | Bio2/prog/STATUS.C | n/a |
| `800693D0` | `800693D0` | `800695D0` | `80069670` | St_disp_name | Bio2/prog/STATUS.C | n/a |
| `8006947C` | `8006947C` | `8006967C` | `8006971C` | Set_iwork | Bio2/prog/STATUS.C | n/a |
| `800694B8` | `800694B8` | `800696B8` | `80069758` | Set_iwork_num | Bio2/prog/STATUS.C | n/a |
| `80069538` | `80069538` | `80069738` | `800697D8` | Check_pl_life | Bio2/prog/STATUS.C | n/a |
| `80069590` | `80069590` | `80069790` | `80069830` | Check_item_space | Bio2/prog/STATUS.C | n/a |
| `800695B0` | `800695B0` | `800697B0` | `80069850` | Check_item_mix | Bio2/prog/STATUS.C | n/a |
| `80069668` | `80069668` | `80069868` | `80069908` | Search_item | Bio2/prog/STATUS.C | n/a |
| `800696CC` | `800696CC` | `800698CC` | `8006996C` | Search_item_id | Bio2/prog/STATUS.C | n/a |
| `80069714` | `80069714` | `80069914` | `800699B4` | Sort_item | Bio2/prog/STATUS.C | n/a |
| `800698B4` | `800698B4` | `80069AB4` | `80069B54` | Shift_item | Bio2/prog/STATUS.C | n/a |
| `80069ADC` | `80069ADC` | `80069CDC` | `80069D7C` | Set_item | Bio2/prog/STATUS.C | n/a |
| `80069BB4` | `80069BB4` | `80069DB4` | `80069E54` | Pix_trans | Bio2/prog/STATUS.C | n/a |
| `80069C40` | `80069C40` | `80069E40` | `80069EE0` | Pix_trans_pl | Bio2/prog/STATUS.C | n/a |
| `80069D88` | `80069D88` | `80069F88` | `8006A028` | Pix_move | Bio2/prog/STATUS.C | n/a |
| `80069E54` | `80069E54` | `8006A054` | `8006A0F4` | Pix_clear | Bio2/prog/STATUS.C | n/a |
| `80069EEC` | `80069EEC` | `8006A0EC` | `8006A18C` | St_pltex_operation | Bio2/prog/STATUS.C | n/a |
| `80069F54` | `80069F54` | `8006A154` | `8006A1F4` | Tama_ck_i | Bio2/prog/STATUS.C | n/a |
| `8006A0CC` | `8006A0CC` | `8006A2CC` | `8006A36C` | Tama_decrease_i | Bio2/prog/STATUS.C | n/a |
| `8006A23C` | `8006A23C` | `8006A43C` | `8006A4DC` | Tama_reload_ck | Bio2/prog/STATUS.C | n/a |
| `8006A2B4` | `8006A2B4` | `8006A4B4` | `8006A554` | Tama_reload | Bio2/prog/STATUS.C | n/a |
| `8006A38C` | `8006A38C` | `8006A58C` | `8006A62C` | Check_cursol_distance | Bio2/prog/STATUS.C | n/a |

### Bio2/prog/ST_SUB00.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `8006A574` | `8006A574` | `8006A774` | `8006A814` | St_init00 | Bio2/prog/ST_SUB00.C | n/a |
| `8006A774` | `8006A72C` | `8006A98C` | `8006AA30` | St_main00 | Bio2/prog/ST_SUB00.C | n/a |
| `8006A7F0` | `8006A7A8` | `8006AA08` | `8006AAAC` | St_menu0_select | Bio2/prog/ST_SUB00.C | n/a |
| `8006A994` | `8006A94C` | `8006ABAC` | `8006AC50` | St_menu0_item | Bio2/prog/ST_SUB00.C | n/a |
| `8006AFFC` | `8006AFB4` | `8006B214` | `8006B2B8` | St_com_use_equip | Bio2/prog/ST_SUB00.C | n/a |
| `8006B358` | `8006B310` | `8006B570` | `8006B614` | St_com_mix | Bio2/prog/ST_SUB00.C | n/a |
| `8006C2B0` | `8006C268` | `8006C4C8` | `8006C56C` | St_com_inspect | Bio2/prog/ST_SUB00.C | n/a |
| `8006C6E4` | `8006C69C` | `8006C8FC` | `8006C9A0` | St_menu0_file | Bio2/prog/ST_SUB00.C | n/a |
| `8006D444` | `8006D3FC` | `8006D65C` | `8006D700` | file_moji_load | Bio2/prog/ST_SUB00.C | n/a |
| `8006D550` | `8006D508` | `8006D768` | `8006D80C` | move_file_tag | Bio2/prog/ST_SUB00.C | n/a |
| `8006D650` | `8006D608` | `8006D868` | `8006D90C` | St_menu0_map | Bio2/prog/ST_SUB00.C | n/a |
| `8006DB44` | `8006DAFC` | `8006DD5C` | `8006DE00` | St_init_map_floor | Bio2/prog/ST_SUB00.C | n/a |
| `8006DCC0` | `8006DC78` | `8006DED8` | `8006DF7C` | St_disp_map_floor | Bio2/prog/ST_SUB00.C | n/a |
| `8006DEA0` | `8006DE58` | `8006E0B8` | `8006E15C` | St_init_disp_map | Bio2/prog/ST_SUB00.C | n/a |
| `8006E120` | `8006E0D8` | `8006E338` | `8006E3DC` | St_disp_map | Bio2/prog/ST_SUB00.C | n/a |
| `8006E7F0` | `8006E7A8` | `8006EA08` | `8006EAAC` | Check_map_no | Bio2/prog/ST_SUB00.C | n/a |
| `8006EAE8` | `8006EAA0` | `8006ED00` | `8006EDA4` | Check_room_no | Bio2/prog/ST_SUB00.C | n/a |
| `8006ECB8` | `8006EC70` | `8006EED0` | `8006EF74` | St_menu1_map | Bio2/prog/ST_SUB00.C | n/a |
| `8006EFD8` | `8006EF90` | `8006F1F0` | `8006F294` | St_init03 | Bio2/prog/ST_SUB00.C | n/a |
| `8006F164` | `8006F11C` | `8006F37C` | `8006F420` | St_main03 | Bio2/prog/ST_SUB00.C | n/a |
| `8006F1C4` | `8006F17C` | `8006F3DC` | `8006F480` | St_disp_map_rooms | Bio2/prog/ST_SUB00.C | n/a |
| `8006F6A8` | `8006F660` | `8006F8C0` | `8006F964` | St_init_map_rooms | Bio2/prog/ST_SUB00.C | n/a |
| `8006F878` | `8006F830` | `8006FA90` | `8006FB34` | St_map_cancel | Bio2/prog/ST_SUB00.C | n/a |
| `8006F8B4` | `8006F86C` | `8006FAE4` | `8006FB88` | St_main_map_rooms | Bio2/prog/ST_SUB00.C | n/a |

### Bio2/prog/ST_SUB01.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `8006F900` | `8006F8B8` | `8006FB30` | `8006FBD4` | St_init01 | Bio2/prog/ST_SUB01.C | n/a |
| `8006FB64` | `8006FB1C` | `8006FD94` | `8006FE38` | St_main01 | Bio2/prog/ST_SUB01.C | n/a |
| `8006FBD4` | `8006FB8C` | `8006FE04` | `8006FEA8` | St_select_menu_m | Bio2/prog/ST_SUB01.C | n/a |
| `8006FC58` | `8006FC10` | `8006FE88` | `8006FF2C` | St_select_item_m | Bio2/prog/ST_SUB01.C | n/a |
| `800703B8` | `80070370` | `800705E8` | `8007068C` | Exchange_item | Bio2/prog/ST_SUB01.C | n/a |
| `80070E58` | `80070E10` | `80071088` | `8007112C` | St_init_itembox | Bio2/prog/ST_SUB01.C | n/a |
| `800710DC` | `80071094` | `8007130C` | `800713B0` | St_disp_itembox | Bio2/prog/ST_SUB01.C | n/a |

### Bio2/prog/ST_SUB02.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80071BA0` | `80071B58` | `80071DD0` | `80071E74` | St_init02 | Bio2/prog/ST_SUB02.C | n/a |
| `80071E14` | `80071DCC` | `80072044` | `800720E8` | St_main02 | Bio2/prog/ST_SUB02.C | n/a |
| `80071EB4` | `80071E6C` | `800720E4` | `80072188` | St_get_check | Bio2/prog/ST_SUB02.C | n/a |
| `80072050` | `80072008` | `80072280` | `80072324` | St_get_item | Bio2/prog/ST_SUB02.C | n/a |
| `800724B4` | `8007246C` | `800726E4` | `80072788` | St_disp_file2 | Bio2/prog/ST_SUB02.C | n/a |
| `8007274C` | `80072704` | `8007297C` | `80072A20` | St_get_file | Bio2/prog/ST_SUB02.C | n/a |

### Bio2/prog/ST_SUB04.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80072C1C` | `80072BD4` | `80072E4C` | `80072EF0` | St_init_disp_num | Bio2/prog/ST_SUB04.C | n/a |
| `80072C6C` | `80072C24` | `80072E9C` | `80072F40` | St_disp_num | Bio2/prog/ST_SUB04.C | n/a |
| `8007300C` | `80072FC4` | `8007323C` | `800732E0` | print_num | Bio2/prog/ST_SUB04.C | n/a |
| `80073250` | `80073208` | `80073480` | `80073524` | St_init_disp_cursol0 | Bio2/prog/ST_SUB04.C | n/a |
| `80073350` | `80073308` | `80073580` | `80073624` | St_disp_cursol0 | Bio2/prog/ST_SUB04.C | n/a |
| `80073578` | `80073530` | `800737A8` | `8007384C` | St_init_disp_cursol1 | Bio2/prog/ST_SUB04.C | n/a |
| `80073674` | `8007362C` | `800738A4` | `80073948` | St_disp_cursol1 | Bio2/prog/ST_SUB04.C | n/a |
| `80073880` | `80073838` | `80073AB0` | `80073B54` | St_init_disp_face | Bio2/prog/ST_SUB04.C | n/a |
| `80073AB0` | `80073A68` | `80073CE0` | `80073D84` | St_disp_face | Bio2/prog/ST_SUB04.C | n/a |
| `80073DA0` | `80073D58` | `80073FD0` | `80074074` | St_init_disp_message | Bio2/prog/ST_SUB04.C | n/a |
| `80073ED0` | `80073E88` | `80074100` | `800741A4` | St_disp_message | Bio2/prog/ST_SUB04.C | n/a |
| `80074014` | `80073FCC` | `80074244` | `800742E8` | St_init_disp_frame | Bio2/prog/ST_SUB04.C | n/a |
| `80074160` | `80074118` | `80074390` | `80074434` | St_disp_frame | Bio2/prog/ST_SUB04.C | n/a |
| `80074300` | `800742B8` | `80074530` | `800745D4` | St_init_disp_menu0 | Bio2/prog/ST_SUB04.C | n/a |
| `800743F8` | `800743B0` | `80074628` | `800746CC` | St_disp_menu0 | Bio2/prog/ST_SUB04.C | n/a |
| `80074610` | `800745C8` | `80074840` | `800748E4` | St_init_disp_menu1 | Bio2/prog/ST_SUB04.C | n/a |
| `80074888` | `80074840` | `80074AB8` | `80074B5C` | St_disp_menu1 | Bio2/prog/ST_SUB04.C | n/a |
| `80074A94` | `80074A4C` | `80074CC4` | `80074D68` | St_init_disp_itemlist | Bio2/prog/ST_SUB04.C | n/a |
| `80074BB0` | `80074B68` | `80074DE0` | `80074E84` | St_disp_itemlist | Bio2/prog/ST_SUB04.C | n/a |
| `80074E80` | `80074E38` | `800750B0` | `80075154` | St_init_disp_equip | Bio2/prog/ST_SUB04.C | n/a |
| `80074F4C` | `80074F04` | `8007517C` | `80075220` | St_disp_equip | Bio2/prog/ST_SUB04.C | n/a |
| `800751EC` | `800751A4` | `8007541C` | `800754C0` | St_init_disp_wall | Bio2/prog/ST_SUB04.C | n/a |
| `8007526C` | `80075224` | `8007549C` | `80075540` | St_disp_wall | Bio2/prog/ST_SUB04.C | n/a |
| `80075360` | `80075318` | `80075590` | `80075634` | St_init_disp_ECG | Bio2/prog/ST_SUB04.C | n/a |
| `800754AC` | `80075464` | `800756DC` | `80075780` | St_disp_ECG | Bio2/prog/ST_SUB04.C | n/a |
| `80075A00` | `800759B8` | `80075C30` | `80075CD4` | St_init_disp_itp | Bio2/prog/ST_SUB04.C | n/a |
| `80075C28` | `80075BE0` | `80075E58` | `80075EFC` | St_disp_itp | Bio2/prog/ST_SUB04.C | n/a |
| `80075DC4` | `80075D7C` | `80075FF4` | `80076098` | St_init_disp_filesel | Bio2/prog/ST_SUB04.C | n/a |
| `80075E98` | `80075E50` | `800760C8` | `8007616C` | St_disp_filesel | Bio2/prog/ST_SUB04.C | n/a |
| `80075FD0` | `80075F88` | `80076200` | `800762A4` | St_init_disp_file | Bio2/prog/ST_SUB04.C | n/a |
| `800761B8` | `80076170` | `800763E8` | `8007648C` | St_disp_file | Bio2/prog/ST_SUB04.C | n/a |
| `80076498` | `80076450` | `800766C8` | `8007676C` | ST_Om_trans | Bio2/prog/ST_SUB04.C | n/a |
| `80076640` | `800765F8` | `80076870` | `80076914` | model_disp | Bio2/prog/ST_SUB04.C | n/a |

### Bio2/prog/SUB.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `800769C4` | `8007697C` | `80076BF4` | `80076C98` | Vram_clr | Bio2/prog/SUB.C | n/a |
| `80076A00` | `800769B8` | `80076C30` | `80076CD4` | Memcpy | Bio2/prog/SUB.C | n/a |
| `80076A28` | `800769E0` | `80076C58` | `80076CFC` | Memclr | Bio2/prog/SUB.C | n/a |
| `80076A40` | `800769F8` | `80076C70` | `80076D14` | Mapping_tim | Bio2/prog/SUB.C | n/a |
| `80076B60` | `80076B18` | `80076D90` | `80076E34` | Mapping_tmd | Bio2/prog/SUB.C | n/a |
| `80076CB0` | `80076C68` | `80076EE0` | `80076F84` | Set_view | Bio2/prog/SUB.C | n/a |
| `80076F88` | `80076F40` | `800771B8` | `8007725C` | Set_light | Bio2/prog/SUB.C | n/a |
| `80077200` | `800771B8` | `80077430` | `800774D4` | Set_Light_data | Bio2/prog/SUB.C | n/a |
| `8007730C` | `800772C4` | `8007753C` | `800775E0` | Flg_on | Bio2/prog/SUB.C | n/a |
| `80077334` | `800772EC` | `80077564` | `80077608` | Flg_off | Bio2/prog/SUB.C | n/a |
| `80077360` | `80077318` | `80077590` | `80077634` | Flg_ck | Bio2/prog/SUB.C | n/a |
| `80077384` | `8007733C` | `800775B4` | `80077658` | Rot_vector | Bio2/prog/SUB.C | n/a |
| `800773EC` | `800773A4` | `8007761C` | `800776C0` | Rot_vector_super | Bio2/prog/SUB.C | n/a |
| `8007746C` | `80077424` | `8007769C` | `80077740` | Rot_add_matrix | Bio2/prog/SUB.C | n/a |
| `80077600` | `800775B8` | `80077830` | `800778D4` | Set_front_pos | Bio2/prog/SUB.C | n/a |
| `8007769C` | `80077654` | `800778CC` | `80077970` | SetSpadStack | Bio2/prog/SUB.C | n/a |
| `800776D8` | `80077690` | `80077908` | `800779AC` | ResetSpadStack | Bio2/prog/SUB.C | n/a |
| `80077708` | `800776C0` | `80077938` | `800779DC` | SetSpadStack2 | Bio2/prog/SUB.C | n/a |
| `8007774C` | `80077704` | `8007797C` | `80077A20` | ResetSpadStack2 | Bio2/prog/SUB.C | n/a |
| `8007777C` | `80077734` | `800779AC` | `80077A50` | Get_work | Bio2/prog/SUB.C | n/a |
| `800777F4` | `800777AC` | `80077A24` | `80077AC8` | Free_work | Bio2/prog/SUB.C | n/a |

### Bio2/prog/TRANS.C

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80077874` | `8007782C` | `80077AA4` | `80077B48` | Prim_trans | Bio2/prog/TRANS.C | n/a |
| `800778F8` | `800778B0` | `80077B28` | `80077BCC` | Trans_pointer_set | Bio2/prog/TRANS.C | n/a |
| `80077924` | `800778DC` | `80077B54` | `80077BF8` | Eff_sprt_trans | Bio2/prog/TRANS.C | n/a |
| `80077ED0` | `80077E88` | `80078100` | `800781A4` | Esp_trans_main | Bio2/prog/TRANS.C | n/a |
| `80078174` | `8007812C` | `800783A4` | `80078448` | Esp_trans_3d | Bio2/prog/TRANS.C | n/a |
| `800783B4` | `8007836C` | `800785E4` | `80078688` | Trans_work_init | Bio2/prog/TRANS.C | n/a |

## SDK region

### SDK `80078400` to `8007D298` (disc 1 en-us)

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80078400` | `800783B8` | `80078630` | `800786D4` | __main | PSYLINK (linker-generated entry stub) | - |
| `80078408` | `800783C0` | `80078638` | `800786DC` | __SN_ENTRY_POINT,stup2 | PSYLINK (linker-generated entry stub) | - |
| `8007842C` | `800783E4` | `8007865C` | `80078700` | stup1 | PSYLINK (linker-generated entry stub) | - |
| `800784A8` | `80078460` | `800786D8` | `8007877C` | stup0 | PSYLINK (linker-generated entry stub) | - |
| `800784C4` | `8007847C` | `800786F4` | `80078798` | SpuClearReverbWorkArea | S_CRWA_LIBSPU_3_7.OBJ:SpuClearReverbWorkArea | PSY-Q 3.7 |
| `80078660` | `80078618` | `80078890` | `80078934` | _spu_init | SPU_LIBSPU_3_7.OBJ:_spu_init | PSY-Q 3.7 |
| `800788F4` | `800788AC` | `80078B24` | `80078BC8` | _spu_writeByIO | SPU_LIBSPU_3_7.OBJ:_spu_writeByIO | PSY-Q 3.7 |
| `80078AC0` | `80078A78` | `80078CF0` | `80078D94` | _spu_FiDMA | SPU_LIBSPU_4_0.OBJ:_spu_FiDMA | PSY-Q 4.0 |
| `80078B80` | `80078B38` | `80078DB0` | `80078E54` | _spu_Fr_ | SPU_LIBSPU_4_0.OBJ:_spu_Fr_ | PSY-Q 4.0 |
| `80078C2C` | `80078BE4` | `80078E5C` | `80078F00` | _spu_t | SPU_LIBSPU_3_7.OBJ:_spu_t | PSY-Q 3.7 |
| `80078EBC` | `80078E74` | `800790EC` | `80079190` | _spu_Fw | SPU_LIBSPU_4_0.OBJ:_spu_Fw | PSY-Q 4.0 |
| `80078F44` | `80078EFC` | `80079174` | `80079218` | _spu_Fr | SPU_LIBSPU_4_0.OBJ:_spu_Fr | PSY-Q 4.0 |
| `80078FAC` | `80078F64` | `800791DC` | `80079280` | _spu_FsetRXX | SPU_LIBSPU_3_3.OBJ:_spu_FsetRXX | PSY-Q 3.3 |
| `80078FF4` | `80078FAC` | `80079224` | `800792C8` | _spu_FsetRXXa | SPU_LIBSPU_3_3.OBJ:_spu_FsetRXXa | PSY-Q 3.3 |
| `80079098` | `80079050` | `800792C8` | `8007936C` | _spu_FgetRXXa | SPU_LIBSPU_3_3.OBJ:_spu_FgetRXXa | PSY-Q 3.3 |
| `800790D4` | `8007908C` | `80079304` | `800793A8` | _spu_FsetPCR | SPU_LIBSPU_3_6.OBJ:_spu_FsetPCR | PSY-Q 3.6 |
| `80079134` | `800790EC` | `80079364` | `80079408` | _spu_FsetDelayW | SPU_LIBSPU_3_6.OBJ:_spu_FsetDelayW | PSY-Q 3.6 |
| `80079160` | `80079118` | `80079390` | `80079434` | _spu_FsetDelayR | SPU_LIBSPU_3_6.OBJ:_spu_FsetDelayR | PSY-Q 3.6 |
| `8007918C` | `80079144` | `800793BC` | `80079460` | _spu_Fw1ts | SPU_LIBSPU_4_0.OBJ:_spu_Fw1ts | PSY-Q 4.0 |
| `800791F4` | `800791AC` | `80079424` | `800794C8` | _SpuInit | S_INI_LIBSPU_3_7.OBJ:_SpuInit | PSY-Q 3.7 |
| `800792EC` | `800792A4` | `8007951C` | `800795C0` | SpuStart | S_INI_LIBSPU_3_7.OBJ:SpuStart | PSY-Q 3.7 |
| `80079368` | `80079320` | `80079598` | `8007963C` | _SpuDataCallback | S_DCB_LIBSPU_3_7.OBJ:_SpuDataCallback | PSY-Q 3.7 |
| `8007938C` | `80079344` | `800795BC` | `80079660` | _SpuIsInAllocateArea | S_M_UTIL_LIBSPU_3_7.OBJ:_SpuIsInAllocateArea | PSY-Q 3.7 |
| `8007940C` | `800793C4` | `8007963C` | `800796E0` | _SpuIsInAllocateArea_ | S_M_UTIL_LIBSPU_3_7.OBJ:_SpuIsInAllocateArea_ | PSY-Q 3.7 |
| `80079498` | `80079450` | `800796C8` | `8007976C` | SpuSetKey | S_SK_LIBSPU_3_7.OBJ:SpuSetKey | PSY-Q 3.7 |
| `80079694` | `8007964C` | `800798C4` | `80079968` | SpuGetKeyStatus | S_GKS_LIBSPU_3_7.OBJ:SpuGetKeyStatus | PSY-Q 3.7 |
| `80079728` | `800796E0` | `80079958` | `800799FC` | SpuSetTransferMode | S_STM_LIBSPU_3_7.OBJ:SpuSetTransferMode | PSY-Q 3.7 |
| `8007975C` | `80079714` | `8007998C` | `80079A30` | SpuGetVoiceAttr | S_GVA_LIBSPU_3_7.OBJ:SpuGetVoiceAttr | PSY-Q 3.7 |
| `80079B40` | `80079AF8` | `80079D70` | `80079E14` | _spu_2pitch | S_N2P_LIBSPU_4_0.OBJ:_spu_2pitch | PSY-Q 4.0 |
| `80079BD0` | `80079B88` | `80079E00` | `80079EA4` | _spu_note2pitch | S_N2P_LIBSPU_4_0.OBJ:_spu_note2pitch | PSY-Q 4.0 |
| `80079D0C` | `80079CC4` | `80079F3C` | `80079FE0` | _spu_pitch2note | S_N2P_LIBSPU_4_0.OBJ:_spu_pitch2note | PSY-Q 4.0 |
| `80079E34` | `80079DEC` | `8007A064` | `8007A108` | _SsClose | SSCLOSE_LIBSND_4_0.OBJ:_SsClose | PSY-Q 4.0 |
| `80079FB0` | `80079F68` | `8007A1E0` | `8007A284` | SsSeqClose | SSCLOSE_LIBSND_3_3.OBJ:SsSeqClose | PSY-Q 3.3 |
| `80079FD4` | `80079F8C` | `8007A204` | `8007A2A8` | SsSepClose | SSCLOSE_LIBSND_3_3.OBJ:SsSepClose | PSY-Q 3.3 |
| `80079FF8` | `80079FB0` | `8007A228` | `8007A2CC` | _SsSndSetDecres | Bio2/lib/SSDECRES.C | unknown/custom |
| `8007A120` | `8007A0D8` | `8007A350` | `8007A3F4` | SsSeqSetDecrescendo | Bio2/lib/SSDECRES.C | unknown/custom |
| `8007A154` | `8007A10C` | `8007A384` | `8007A428` | SsSepSetDecrescendo | Bio2/lib/SSDECRES.C | unknown/custom |
| `8007A188` | `8007A140` | `8007A3B8` | `8007A45C` | _SsSndSetVolData | VOL_LIBSND_4_0.OBJ:_SsSndSetVolData | PSY-Q 4.0 |
| `8007A280` | `8007A238` | `8007A4B0` | `8007A554` | SsEnd | SSEND_LIBSND_3_7.OBJ:SsEnd | PSY-Q 3.7 |
| `8007A344` | `8007A2FC` | `8007A574` | `8007A618` | _SsInit | SSINIT_LIBSND_3_7.OBJ:_SsInit | PSY-Q 3.7 |
| `8007A42C` | `8007A3E4` | `8007A65C` | `8007A700` | SsInit | SSINIT_C_LIBSND_3_5.OBJ:SsInit | PSY-Q 3.5 |
| `8007A45C` | `8007A414` | `8007A68C` | `8007A730` | SpuInit | S_I_LIBSPU_3_3.OBJ:SpuInit | PSY-Q 3.3 |
| `8007A47C` | `8007A434` | `8007A6AC` | `8007A750` | SsSetLoop | SSLOOP_LIBSND_4_0.OBJ:SsSetLoop | PSY-Q 4.0 |
| `8007A4BC` | `8007A474` | `8007A6EC` | `8007A790` | SsIsEos | SSLOOP_LIBSND_4_0.OBJ:SsIsEos | PSY-Q 4.0 |
| `8007A4FC` | `8007A4B4` | `8007A72C` | `8007A7D0` | SsSeqOpen | SSOPENQ_LIBSND_4_0.OBJ:SsSeqOpen | PSY-Q 4.0 |
| `8007A81C` | `8007A7D4` | `8007AA4C` | `8007AAF0` | _SsContBankChange | CC_0_LIBSND_4_0.OBJ:_SsContBankChange | PSY-Q 4.0 |
| `8007A894` | `8007A84C` | `8007AAC4` | `8007AB68` | _SsContDataEntry | CC_6_LIBSND_4_0.OBJ:_SsContDataEntry | PSY-Q 4.0 |
| `8007ACBC` | `8007AC74` | `8007AEEC` | `8007AF90` | _SsContMainVol | CC_7_LIBSND_4_0.OBJ:_SsContMainVol | PSY-Q 4.0 |
| `8007AD8C` | `8007AD44` | `8007AFBC` | `8007B060` | _SsContPanpot | CC_10_LIBSND_4_0.OBJ:_SsContPanpot | PSY-Q 4.0 |
| `8007AE54` | `8007AE0C` | `8007B084` | `8007B128` | _SsContExpression | CC_11_LIBSND_4_0.OBJ:_SsContExpression | PSY-Q 4.0 |
| `8007AF3C` | `8007AEF4` | `8007B16C` | `8007B210` | _SsContDamper | CC_64_LIBSND_4_0.OBJ:_SsContDamper | PSY-Q 4.0 |
| `8007AFE4` | `8007AF9C` | `8007B214` | `8007B2B8` | _SsContExternal | CC_91_LIBSND_4_0.OBJ:_SsContExternal | PSY-Q 4.0 |
| `8007B06C` | `8007B024` | `8007B29C` | `8007B340` | _SsContNrpn1 | CC_98_LIBSND_4_0.OBJ:_SsContNrpn1 | PSY-Q 4.0 |
| `8007B19C` | `8007B154` | `8007B3CC` | `8007B470` | _SsContNrpn2 | CC_99_LIBSND_4_0.OBJ:_SsContNrpn2 | PSY-Q 4.0 |
| `8007B2D0` | `8007B288` | `8007B500` | `8007B5A4` | _SsContRpn1 | CC_100_LIBSND_4_0.OBJ:_SsContRpn1 | PSY-Q 4.0 |
| `8007B340` | `8007B2F8` | `8007B570` | `8007B614` | _SsContRpn2 | CC_101_LIBSND_4_0.OBJ:_SsContRpn2 | PSY-Q 4.0 |
| `8007B3B0` | `8007B368` | `8007B5E0` | `8007B684` | _SsContResetAll | CC_121_LIBSND_4_0.OBJ:_SsContResetAll | PSY-Q 4.0 |
| `8007B46C` | `8007B424` | `8007B69C` | `8007B740` | _SsSetNrpnVabAttr0 | DE_0_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr0 | PSY-Q 3.6 |
| `8007B4FC` | `8007B4B4` | `8007B72C` | `8007B7D0` | _SsSetNrpnVabAttr1 | DE_1_LIBSND_3_7.OBJ:_SsSetNrpnVabAttr1 | PSY-Q 3.7 |
| `8007B5B8` | `8007B570` | `8007B7E8` | `8007B88C` | _SsSetNrpnVabAttr2 | DE_2_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr2 | PSY-Q 3.6 |
| `8007B648` | `8007B600` | `8007B878` | `8007B91C` | _SsSetNrpnVabAttr3 | DE_3_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr3 | PSY-Q 3.6 |
| `8007B6D8` | `8007B690` | `8007B908` | `8007B9AC` | _SsSetNrpnVabAttr4 | DE_4_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr4 | PSY-Q 3.6 |
| `8007B78C` | `8007B744` | `8007B9BC` | `8007BA60` | _SsUtResolveADSR | ADSR_LIBSND_3_3.OBJ:_SsUtResolveADSR | PSY-Q 3.3 |
| `8007B7E8` | `8007B7A0` | `8007BA18` | `8007BABC` | _SsUtBuildADSR | CCADSR_LIBSND_4_0.OBJ:_SsUtBuildADSR | PSY-Q 4.0 |
| `8007B888` | `8007B840` | `8007BAB8` | `8007BB5C` | _SsSetNrpnVabAttr5 | DE_5_LIBSND_3_7.OBJ:_SsSetNrpnVabAttr5 | PSY-Q 3.7 |
| `8007B940` | `8007B8F8` | `8007BB70` | `8007BC14` | _SsSetNrpnVabAttr6 | DE_6_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr6 | PSY-Q 3.6 |
| `8007B9F0` | `8007B9A8` | `8007BC20` | `8007BCC4` | _SsSetNrpnVabAttr7 | DE_7_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr7 | PSY-Q 3.6 |
| `8007BAA0` | `8007BA58` | `8007BCD0` | `8007BD74` | _SsSetNrpnVabAttr8 | DE_8_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr8 | PSY-Q 3.6 |
| `8007BB54` | `8007BB0C` | `8007BD84` | `8007BE28` | _SsSetNrpnVabAttr9 | DE_9_LIBSND_3_7.OBJ:_SsSetNrpnVabAttr9 | PSY-Q 3.7 |
| `8007BC0C` | `8007BBC4` | `8007BE3C` | `8007BEE0` | _SsSetNrpnVabAttr10 | DE_10_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr10 | PSY-Q 3.6 |
| `8007BCC0` | `8007BC78` | `8007BEF0` | `8007BF94` | _SsSetNrpnVabAttr11 | DE_11_LIBSND_3_7.OBJ:_SsSetNrpnVabAttr11 | PSY-Q 3.7 |
| `8007BD68` | `8007BD20` | `8007BF98` | `8007C03C` | _SsSetNrpnVabAttr12 | DE_12_LIBSND_3_7.OBJ:_SsSetNrpnVabAttr12 | PSY-Q 3.7 |
| `8007BE44` | `8007BDFC` | `8007C074` | `8007C118` | _SsSetNrpnVabAttr13 | DE_13_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr13 | PSY-Q 3.6 |
| `8007BEE4` | `8007BE9C` | `8007C114` | `8007C1B8` | _SsSetNrpnVabAttr14 | DE_14_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr14 | PSY-Q 3.6 |
| `8007BF84` | `8007BF3C` | `8007C1B4` | `8007C258` | _SsSetNrpnVabAttr15 | DE_15_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr15 | PSY-Q 3.6 |
| `8007BFA8` | `8007BF60` | `8007C1D8` | `8007C27C` | _SsSetNrpnVabAttr16 | DE_16_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr16 | PSY-Q 3.6 |
| `8007BFD0` | `8007BF88` | `8007C200` | `8007C2A4` | _SsSetNrpnVabAttr17 | DE_17_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr17 | PSY-Q 3.6 |
| `8007BFF4` | `8007BFAC` | `8007C224` | `8007C2C8` | _SsSetNrpnVabAttr18 | DE_18_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr18 | PSY-Q 3.6 |
| `8007C018` | `8007BFD0` | `8007C248` | `8007C2EC` | _SsSetNrpnVabAttr19 | DE_19_LIBSND_3_6.OBJ:_SsSetNrpnVabAttr19 | PSY-Q 3.6 |
| `8007C03C` | `8007BFF4` | `8007C26C` | `8007C310` | _SsSetPitchBend | MIDIBEND_LIBSND_4_0.OBJ:_SsSetPitchBend | PSY-Q 4.0 |
| `8007C0EC` | `8007C0A4` | `8007C31C` | `8007C3C0` | _SsSetControlChange | MIDICC_LIBSND_4_0.OBJ:_SsSetControlChange | PSY-Q 4.0 |
| `8007C324` | `8007C2DC` | `8007C554` | `8007C5F8` | _SsGetMetaEvent | MIDIMETA_LIBSND_4_0.OBJ:_SsGetMetaEvent | PSY-Q 4.0 |
| `8007C4F4` | `8007C4AC` | `8007C724` | `8007C7C8` | _SsNoteOn | Bio2/lib/MIDINOTE.C | unknown/custom |
| `8007C5C8` | `8007C580` | `8007C7F8` | `8007C89C` | _SsSetProgramChange | MIDIPROG_LIBSND_4_0.OBJ:_SsSetProgramChange | PSY-Q 4.0 |
| `8007C638` | `8007C5F0` | `8007C868` | `8007C90C` | _SsReadDeltaValue | MIDITIME_LIBSND_4_0.OBJ:_SsReadDeltaValue | PSY-Q 4.0 |
| `8007C6E8` | `8007C6A0` | `8007C918` | `8007C9BC` | _SsInitSoundSeq | SEQINIT_LIBSND_4_0.OBJ:_SsInitSoundSeq | PSY-Q 4.0 |
| `8007CA34` | `8007C9EC` | `8007CC64` | `8007CD08` | _SsSndSetPauseMode | SSPAUSE_LIBSND_4_0.OBJ:_SsSndSetPauseMode | PSY-Q 4.0 |
| `8007CB04` | `8007CABC` | `8007CD34` | `8007CDD8` | SsSeqPause | SSPAUSE_LIBSND_3_3.OBJ:SsSeqPause | PSY-Q 3.3 |
| `8007CB2C` | `8007CAE4` | `8007CD5C` | `8007CE00` | SsSepPause | SSPAUSE_LIBSND_3_3.OBJ:SsSepPause | PSY-Q 3.3 |
| `8007CB58` | `8007CB10` | `8007CD88` | `8007CE2C` | SsSeqPlay | SSPLAY_LIBSND_3_3.OBJ:SsSeqPlay | PSY-Q 3.3 |
| `8007CB90` | `8007CB48` | `8007CDC0` | `8007CE64` | SsSepPlay | SSPLAY_LIBSND_3_3.OBJ:SsSepPlay | PSY-Q 3.3 |
| `8007CBC8` | `8007CB80` | `8007CDF8` | `8007CE9C` | SsQuit | SSINIT_LIBSND_3_3.OBJ:SsQuit | PSY-Q 3.3 |
| `8007CBE8` | `8007CBA0` | `8007CE18` | `8007CEBC` | SpuQuit | S_Q_LIBSPU_3_7.OBJ:SpuQuit | PSY-Q 3.7 |
| `8007CC64` | `8007CC1C` | `8007CE94` | `8007CF38` | _SsSndSetReplayMode | SSREPLAY_LIBSND_4_0.OBJ:_SsSndSetReplayMode | PSY-Q 4.0 |
| `8007CD00` | `8007CCB8` | `8007CF30` | `8007CFD4` | SsSeqReplay | SSREPLAY_LIBSND_3_3.OBJ:SsSeqReplay | PSY-Q 3.3 |
| `8007CD28` | `8007CCE0` | `8007CF58` | `8007CFFC` | SsSepReplay | SSREPLAY_LIBSND_3_3.OBJ:SsSepReplay | PSY-Q 3.3 |
| `8007CD54` | `8007CD0C` | `8007CF84` | `8007D028` | Snd_SetPlayMode | Bio2/lib/PLAYMODE.C | unknown/custom |
| `8007CE70` | `8007CE28` | `8007D0A0` | `8007D144` | SsSetSerialAttr | SSSATTR_LIBSND_3_7.OBJ:SsSetSerialAttr | PSY-Q 3.7 |
| `8007CF04` | `8007CEBC` | `8007D134` | `8007D1D8` | SpuSetCommonAttr | S_SCA_LIBSPU_3_7.OBJ:SpuSetCommonAttr | PSY-Q 3.7 |
| `8007D298` | `8007D250` | `8007D4C8` | `8007D56C` | SsSetMVol | SSSMV_LIBSND_3_7.OBJ:SsSetMVol | PSY-Q 3.7 |

### SDK `8007D2E8` to `80085368` (disc 1 en-us)

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `8007D2E8` | `8007D2A0` | `8007D518` | `8007D5BC` | SsSetRVol | SSSRV_LIBSND_3_7.OBJ:SsSetRVol | PSY-Q 3.7 |
| `8007D370` | `8007D328` | `8007D5A0` | `8007D644` | SpuSetReverbDepth | S_SRD_LIBSPU_3_5.OBJ:SpuSetReverbDepth | PSY-Q 3.5 |
| `8007D3E8` | `8007D3A0` | `8007D618` | `8007D6BC` | _SsStart | SSSTART_LIBSND_3_7.OBJ:_SsStart | PSY-Q 3.7 |
| `8007D650` | `8007D608` | `8007D880` | `8007D924` | SsStart | SSSTART_LIBSND_3_7.OBJ:SsStart | PSY-Q 3.7 |
| `8007D670` | `8007D628` | `8007D8A0` | `8007D944` | SsStart2 | SSINIT_LIBSND_3_3.OBJ:SsStart2 | PSY-Q 3.3 |
| `8007D690` | `8007D648` | `8007D8C0` | `8007D964` | _SsTrapIntrVSync | SSSTART_LIBSND_3_5.OBJ:_SsTrapIntrVSync | PSY-Q 3.5 |
| `8007D6D0` | `8007D688` | `8007D900` | `8007D9A4` | _SsSeqCalledTbyT_1per2 | SSSTART_LIBSND_3_7.OBJ:_SsSeqCalledTbyT_1per2 | PSY-Q 3.7 |
| `8007D720` | `8007D6D8` | `8007D950` | `8007D9F4` | SsSeqCalledTbyT | SSCALL_LIBSND_4_0.OBJ:SsSeqCalledTbyT | PSY-Q 4.0 |
| `8007D994` | `8007D94C` | `8007DBC4` | `8007DC68` | _SsSndCrescendo | Bio2/lib/CRES.C | unknown/custom |
| `8007DCB4` | `8007DC6C` | `8007DEE4` | `8007DF88` | _SsSndDecrescendo | Bio2/lib/DECRES.C | unknown/custom |
| `8007E060` | `8007E018` | `8007E290` | `8007E334` | _SsSndPause | PAUSE_LIBSND_4_0.OBJ:_SsSndPause | PSY-Q 4.0 |
| `8007E0FC` | `8007E0B4` | `8007E32C` | `8007E3D0` | _SsSndPlay | PLAY_LIBSND_3_5.OBJ:_SsSndPlay | PSY-Q 3.5 |
| `8007E128` | `8007E0E0` | `8007E358` | `8007E3FC` | _SsSeqPlay | Bio2/lib/MIDIREAD.C | unknown/custom |
| `8007E230` | `8007E1E8` | `8007E460` | `8007E504` | _SsSeqGetEof | Bio2/lib/MIDIREAD.C | unknown/custom |
| `8007E474` | `8007E42C` | `8007E6A4` | `8007E748` | _SsGetSeqData | Bio2/lib/MIDIREAD.C | unknown/custom |
| `8007E818` | `8007E7D0` | `8007EA48` | `8007EAEC` | _SsSndNextSep | NEXT_LIBSND_4_0.OBJ:_SsSndNextSep | PSY-Q 4.0 |
| `8007E914` | `8007E8CC` | `8007EB44` | `8007EBE8` | _SsSndReplay | REPLAY_LIBSND_4_0.OBJ:_SsSndReplay | PSY-Q 4.0 |
| `8007E974` | `8007E92C` | `8007EBA4` | `8007EC48` | _SsSndStop | SSSTOP_LIBSND_4_0_Ver_2.OBJ:_SsSndStop | stock(unknown ver) |
| `8007EAF8` | `8007EAB0` | `8007ED28` | `8007EDCC` | SsSeqStop | SSSTOP_LIBSND_3_6.OBJ:SsSeqStop | PSY-Q 3.6 |
| `8007EB20` | `8007EAD8` | `8007ED50` | `8007EDF4` | SsSepStop | SSSTOP_LIBSND_3_6.OBJ:SsSepStop | PSY-Q 3.6 |
| `8007EB4C` | `8007EB04` | `8007ED7C` | `8007EE20` | SsSetSerialVol | SSSV_LIBSND_3_7.OBJ:SsSetSerialVol | PSY-Q 3.7 |
| `8007EC48` | `8007EC00` | `8007EE78` | `8007EF1C` | SsSetTableSize | SSTABLE_LIBSND_4_0.OBJ:SsSetTableSize | PSY-Q 4.0 |
| `8007EE20` | `8007EDD8` | `8007F050` | `8007F0F4` | SsSetTickMode | SSTICK_LIBSND_3_7.OBJ:SsSetTickMode | PSY-Q 3.7 |
| `8007EF8C` | `8007EF44` | `8007F1BC` | `8007F260` | _SsSndSetVol | Bio2/lib/SSVOL.C | unknown/custom |
| `8007F018` | `8007EFD0` | `8007F248` | `8007F2EC` | SsSeqSetVol | Bio2/lib/SSVOL.C | unknown/custom |
| `8007F078` | `8007F030` | `8007F2A8` | `8007F34C` | SsSepSetVol | Bio2/lib/SSVOL.C | unknown/custom |
| `8007F104` | `8007F0BC` | `8007F334` | `8007F3D8` | SsSeqGetVol | Bio2/lib/SSVOL.C | unknown/custom |
| `8007F138` | `8007F0F0` | `8007F368` | `8007F40C` | _SsSndTempo | TEMPO_LIBSND_4_0.OBJ:_SsSndTempo | PSY-Q 4.0 |
| `8007F358` | `8007F310` | `8007F588` | `8007F62C` | SsUtAllKeyOff | Bio2/lib/UT_AKO.C | unknown/custom |
| `8007F478` | `8007F430` | `8007F6A8` | `8007F74C` | sub_8007F478 | Bio2/lib/UT_AKO.C | unknown/custom |
| `8007FA84` | `8007FA3C` | `8007FCB4` | `8007FD58` | SsUtGetProgAtr | UT_GPA_LIBSND_3_7.OBJ:SsUtGetProgAtr | PSY-Q 3.7 |
| `8007FB8C` | `8007FB44` | `8007FDBC` | `8007FE60` | SsUtGetVagAtr | UT_GVA_LIBSND_3_7.OBJ:SsUtGetVagAtr | PSY-Q 3.7 |
| `8007FDC8` | `8007FD80` | `8007FFF8` | `8008009C` | SsUtKeyOn | LIBSND.LIB:UT_KEY:SsUtKeyOn | custom-built (tools/custom-sdk) |
| `80080164` | `8008011C` | `80080394` | `80080438` | SsUtKeyOff | Bio2/lib/UT_KEY.C | unknown/custom |
| `800802B8` | `80080270` | `800804E8` | `8008058C` | SsUtKeyOnV | LIBSND.LIB:UT_KEYV:SsUtKeyOnV | custom-built (tools/custom-sdk) |
| `8008064C` | `80080604` | `8008087C` | `80080920` | SsUtKeyOffV | Bio2/lib/UT_KEYV.C | unknown/custom |
| `800806C4` | `8008067C` | `800808F4` | `80080998` | SsUtSetReverbDelay | UT_RDEL_LIBSND_3_7.OBJ:SsUtSetReverbDelay | PSY-Q 3.7 |
| `80080704` | `800806BC` | `80080934` | `800809D8` | SpuSetReverbModeParam | S_SRMP_LIBSPU_3_7.OBJ:SpuSetReverbModeParam | PSY-Q 3.7 |
| `80080BFC` | `80080BB4` | `80080E2C` | `80080ED0` | _spu_setReverbAttr | S_SRA_LIBSPU_3_7.OBJ:_spu_setReverbAttr | PSY-Q 3.7 |
| `800810CC` | `80081084` | `800812FC` | `800813A0` | SsUtSetReverbDepth | UT_RDEP_LIBSND_3_7.OBJ:SsUtSetReverbDepth | PSY-Q 3.7 |
| `80081164` | `8008111C` | `80081394` | `80081438` | SsUtSetReverbType | UT_REV_LIBSND_3_7.OBJ:SsUtSetReverbType | PSY-Q 3.7 |
| `80081208` | `800811C0` | `80081438` | `800814DC` | SsUtGetReverbType | UT_REV_2.OBJ:SsUtGetReverbType | stock(all versions identical) |
| `80081218` | `800811D0` | `80081448` | `800814EC` | SpuSetReverb | S_SR_LIBSPU_3_7.OBJ:SpuSetReverb | PSY-Q 3.7 |
| `800812E8` | `800812A0` | `80081518` | `800815BC` | SsUtSetReverbFeedback | UT_RFB_LIBSND_3_7.OBJ:SsUtSetReverbFeedback | PSY-Q 3.7 |
| `80081328` | `800812E0` | `80081558` | `800815FC` | SsUtReverbOff | UT_REV_LIBSND_3_3.OBJ:SsUtReverbOff | PSY-Q 3.3 |
| `80081348` | `80081300` | `80081578` | `8008161C` | SsUtReverbOn | UT_RON_LIBSND_3_7.OBJ:SsUtReverbOn | PSY-Q 3.7 |
| `80081368` | `80081320` | `80081598` | `8008163C` | SsUtSetVagAtr | UT_SVA_LIBSND_3_7.OBJ:SsUtSetVagAtr | PSY-Q 3.7 |
| `80081530` | `800814E8` | `80081760` | `80081804` | SsUtGetDetVVol | Bio2/lib/UT_VVOL.C | unknown/custom |
| `8008156C` | `80081524` | `8008179C` | `80081840` | SsUtSetDetVVol | Bio2/lib/UT_VVOL.C | unknown/custom |
| `800815D8` | `80081590` | `80081808` | `800818AC` | SsUtGetVVol | Bio2/lib/UT_VVOL.C | unknown/custom |
| `80081688` | `80081640` | `800818B8` | `8008195C` | SsUtSetVVol | Bio2/lib/UT_VVOL.C | unknown/custom |
| `80081714` | `800816CC` | `80081944` | `800819E8` | SpuGetVoiceVolume | S_GVV_LIBSPU_3_7.OBJ:SpuGetVoiceVolume | PSY-Q 3.7 |
| `80081774` | `8008172C` | `800819A4` | `80081A48` | _SsVmAlloc | Bio2/lib/VM_ALOC1.C | unknown/custom |
| `80081A00` | `800819B8` | `80081C30` | `80081CD4` | SpuSetNoiseVoice | S_SNV_LIBSPU_3_7.OBJ:SpuSetNoiseVoice | PSY-Q 3.7 |
| `80081A24` | `800819DC` | `80081C54` | `80081CF8` | _SpuSetAnyVoice | Bio2/lib/S_SAV.C | unknown/custom |
| `80081CEC` | `80081CA4` | `80081F1C` | `80081FC0` | _SsVmDoAllocate | Bio2/lib/VM_ALOC2.C | unknown/custom |
| `80081EFC` | `80081EB4` | `8008212C` | `800821D0` | _SsVmDamperOff | VM_DOFF_LIBSND_3_7.OBJ:_SsVmDamperOff | PSY-Q 3.7 |
| `80081F0C` | `80081EC4` | `8008213C` | `800821E0` | _SsVmDamperOn | VM_DON_LIBSND_3_7.OBJ:_SsVmDamperOn | PSY-Q 3.7 |
| `80081F20` | `80081ED8` | `80082150` | `800821F4` | _SsVmFlush | Bio2/lib/VM_F.C | unknown/custom |
| `8008235C` | `80082314` | `8008258C` | `80082630` | SpuSetReverbVoice | S_SRV_LIBSPU_3_7.OBJ:SpuSetReverbVoice | PSY-Q 3.7 |
| `80082380` | `80082338` | `800825B0` | `80082654` | SpuGetVoiceEnvelope | S_GVEX_LIBSPU_3_6.OBJ:SpuGetVoiceEnvelope | PSY-Q 3.6 |
| `8008239C` | `80082354` | `800825CC` | `80082670` | _SsVmInit | Bio2/lib/VM_INIT.C | unknown/custom |
| `800826BC` | `80082674` | `800828EC` | `80082990` | SpuInitMalloc | S_M_INIT_LIBSPU_3_3.OBJ:SpuInitMalloc | PSY-Q 3.3 |
| `80082710` | `800826C8` | `80082940` | `800829E4` | _spu_setInTransfer | S_IT_LIBSPU_3_7.OBJ:_spu_setInTransfer | PSY-Q 3.7 |
| `8008273C` | `800826F4` | `8008296C` | `80082A10` | _spu_getInTransfer | S_IT_LIBSPU_3_6.OBJ:_spu_getInTransfer | PSY-Q 3.6 |
| `80082754` | `8008270C` | `80082984` | `80082A28` | _SsVmKeyOn | LIBSND.LIB:VM_KEY:_SsVmKeyOn | custom-built (tools/custom-sdk) |
| `80082CD8` | `80082C90` | `80082F08` | `80082FAC` | _SsVmKeyOff | Bio2/lib/VM_KEY.C | unknown/custom |
| `80082E24` | `80082DDC` | `80083054` | `800830F8` | _SsVmSeKeyOn | VM_KEY_LIBSND_3_7.OBJ:_SsVmSeKeyOn | PSY-Q 3.7 |
| `80082F10` | `80082EC8` | `80083140` | `800831E4` | _SsVmSeKeyOff | Bio2/lib/VM_KEY.C | unknown/custom |
| `80082F44` | `80082EFC` | `80083174` | `80083218` | KeyOnCheck | Bio2/lib/VM_KEY.C | unknown/custom |
| `80082F4C` | `80082F04` | `8008317C` | `80083220` | note2pitch | VM_N2P_LIBSND_3_7.OBJ:note2pitch | PSY-Q 3.7 |
| `80083010` | `80082FC8` | `80083240` | `800832E4` | note2pitch2 | VM_N2P_LIBSND_3_7.OBJ:note2pitch2 | PSY-Q 3.7 |
| `8008310C` | `800830C4` | `8008333C` | `800833E0` | vmNoiseOn | LIBSND.LIB:VM_NO1:vmNoiseOn | custom-built (tools/custom-sdk) |
| `800835E8` | `800835A0` | `80083818` | `800838BC` | SpuSetNoiseClock | S_SNC_LIBSPU_3_7.OBJ:SpuSetNoiseClock | PSY-Q 3.7 |
| `80083638` | `800835F0` | `80083868` | `8008390C` | sub_80083638 | Bio2/lib/VM_NOWOF.C | unknown/custom |
| `80083690` | `80083648` | `800838C0` | `80083964` | _SsVmKeyOffNow | Bio2/lib/VM_NOWOF.C | unknown/custom |
| `80083760` | `80083718` | `80083990` | `80083A34` | _SsVmKeyOnNow | LIBSND.LIB:VM_NOWON:_SsVmKeyOnNow | custom-built (tools/custom-sdk) |
| `80083C2C` | `80083BE4` | `80083E5C` | `80083F00` | _SsVmPBVoice | Bio2/lib/VM_PB.C | unknown/custom |
| `80083E2C` | `80083DE4` | `8008405C` | `80084100` | _SsVmPitchBend | Bio2/lib/VM_PB.C | unknown/custom |
| `80083F1C` | `80083ED4` | `8008414C` | `800841F0` | _SsVmSetProgVol | VM_PROG_LIBSND_3_7.OBJ:_SsVmSetProgVol | PSY-Q 3.7 |
| `80083F90` | `80083F48` | `800841C0` | `80084264` | _SsVmGetProgVol | VM_PROG_LIBSND_3_7.OBJ:_SsVmGetProgVol | PSY-Q 3.7 |
| `80083FE4` | `80083F9C` | `80084214` | `800842B8` | _SsVmSetProgPan | VM_PROG_LIBSND_3_7.OBJ:_SsVmSetProgPan | PSY-Q 3.7 |
| `80084058` | `80084010` | `80084288` | `8008432C` | _SsVmGetProgPan | VM_PROG_LIBSND_3_7.OBJ:_SsVmGetProgPan | PSY-Q 3.7 |
| `800840AC` | `80084064` | `800842DC` | `80084380` | _SsVmSetSeqVol | LIBSND.LIB:VM_SEQ:_SsVmSetSeqVol | custom-built (tools/custom-sdk) |
| `800845E8` | `800845A0` | `80084818` | `800848BC` | _SsVmGetSeqVol | VM_SEQ_LIBSND_4_0.OBJ:_SsVmGetSeqVol | PSY-Q 4.0 |
| `8008464C` | `80084604` | `8008487C` | `80084920` | _SsVmGetSeqLVol | VM_SEQ_LIBSND_4_0.OBJ:_SsVmGetSeqLVol | PSY-Q 4.0 |
| `80084694` | `8008464C` | `800848C4` | `80084968` | _SsVmGetSeqRVol | VM_SEQ_LIBSND_4_0.OBJ:_SsVmGetSeqRVol | PSY-Q 4.0 |
| `800846DC` | `80084694` | `8008490C` | `800849B0` | _SsVmSeqKeyOff | LIBSND.LIB:VM_SEQ:_SsVmSeqKeyOff | custom-built (tools/custom-sdk) |
| `80084778` | `80084730` | `800849A8` | `80084A4C` | _SsVmSelectToneAndVag | VM_STAV_LIBSND_3_7.OBJ:_SsVmSelectToneAndVag | PSY-Q 3.7 |
| `8008482C` | `800847E4` | `80084A5C` | `80084B00` | _SsVmSetVol | LIBSND.LIB:VM_VOL:_SsVmSetVol | custom-patch (binary byte-patch in tools/sdklibbuild.c; no Bio2/lib source file) |
| `80084DA8` | `80084D60` | `80084FD8` | `8008507C` | _SsVmVSetUp | VM_VSU_LIBSND_3_7.OBJ:_SsVmVSetUp | PSY-Q 3.7 |
| `80084E6C` | `80084E24` | `8008509C` | `80085140` | SsSetMono | VS_MONO_LIBSND_3_7.OBJ:SsSetMono | PSY-Q 3.7 |
| `80084E80` | `80084E38` | `800850B0` | `80085154` | SsSetStereo | VS_MONO_LIBSND_2_6.OBJ:SsSetStereo | PSY-Q 2.6 |
| `80084E90` | `80084E48` | `800850C0` | `80085164` | SsSetReservedVoice | VS_SRV_LIBSND_3_7.OBJ:SsSetReservedVoice | PSY-Q 3.7 |
| `80084EC0` | `80084E78` | `800850F0` | `80085194` | SsVabClose | VS_VAB_LIBSND_3_7.OBJ:SsVabClose | PSY-Q 3.7 |
| `80084F44` | `80084EFC` | `80085174` | `80085218` | SpuFree | S_M_F_LIBSPU_3_3.OBJ:SpuFree | PSY-Q 3.3 |
| `80084FC0` | `80084F78` | `800851F0` | `80085294` | _spu_gcSPU | S_M_INT_LIBSPU_3_7.OBJ:_spu_gcSPU | PSY-Q 3.7 |
| `800852C8` | `80085280` | `800854F8` | `8008559C` | SsVabFakeBody | VS_VFB_LIBSND_3_7.OBJ:SsVabFakeBody | PSY-Q 3.7 |
| `80085338` | `800852F0` | `80085568` | `8008560C` | SsVabOpenHead | VS_VH_LIBSND_2_6.OBJ:SsVabOpenHead | PSY-Q 2.6 |
| `80085368` | `80085320` | `80085598` | `8008563C` | SsVabOpenHeadSticky | VS_VH_LIBSND_3_7.OBJ:SsVabOpenHeadSticky | PSY-Q 3.7 |

### SDK `80085398` to `8008A5A8` (disc 1 en-us)

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80085398` | `80085350` | `800855C8` | `8008566C` | SsVabFakeHead | VS_VH_LIBSND_3_7.OBJ:SsVabFakeHead | PSY-Q 3.7 |
| `800853C8` | `80085380` | `800855F8` | `8008569C` | SsVabOpenHeadWithMode | VS_VH_LIBSND_3_7.OBJ:SsVabOpenHeadWithMode | PSY-Q 3.7 |
| `800857A4` | `8008575C` | `800859D4` | `80085A78` | SpuMalloc | S_M_M_LIBSPU_3_7.OBJ:SpuMalloc | PSY-Q 3.7 |
| `80085A6C` | `80085A24` | `80085C9C` | `80085D40` | SsVabTransBody | VS_VTB_LIBSND_3_7.OBJ:SsVabTransBody | PSY-Q 3.7 |
| `80085B2C` | `80085AE4` | `80085D5C` | `80085E00` | SpuWrite | S_W_LIBSPU_3_6.OBJ:SpuWrite | PSY-Q 3.6 |
| `80085B8C` | `80085B44` | `80085DBC` | `80085E60` | SpuSetTransferStartAddr | S_STSA_LIBSPU_3_7.OBJ:SpuSetTransferStartAddr | PSY-Q 3.7 |
| `80085BE4` | `80085B9C` | `80085E14` | `80085EB8` | SsVabTransBodyPartly | VS_VTBP_LIBSND_3_7.OBJ:SsVabTransBodyPartly | PSY-Q 3.7 |
| `80085D44` | `80085CFC` | `80085F74` | `80086018` | SpuWritePartly | S_WP_LIBSPU_3_6.OBJ:SpuWritePartly | PSY-Q 3.6 |
| `80085DD0` | `80085D88` | `80086000` | `800860A4` | SsVabTransCompleted | VS_VTC_LIBSND_2_6.OBJ:SsVabTransCompleted | PSY-Q 2.6 |
| `80085DF8` | `80085DB0` | `80086028` | `800860CC` | SpuIsTransferCompleted | S_ITC_LIBSPU_3_7.OBJ:SpuIsTransferCompleted | PSY-Q 3.7 |
| `80085EA0` | `80085E58` | `800860D0` | `80086174` | VSync | VSYNC_LIBETC_3_7.OBJ:VSync | PSY-Q 3.7 |
| `80085FE8` | `80085FA0` | `80086218` | `800862BC` | v_wait | VSYNC_LIBETC_3_7.OBJ:v_wait | PSY-Q 3.7 |
| `80086084` | `8008603C` | `800862B4` | `80086358` | ResetCallback | INTR_LIBETC_3_3.OBJ:ResetCallback | PSY-Q 3.3 |
| `800860B4` | `8008606C` | `800862E4` | `80086388` | InterruptCallback | INTR_LIBETC_3_3.OBJ:InterruptCallback | PSY-Q 3.3 |
| `800860E4` | `8008609C` | `80086314` | `800863B8` | DMACallback | INTR_LIBETC_3_3.OBJ:DMACallback | PSY-Q 3.3 |
| `80086114` | `800860CC` | `80086344` | `800863E8` | VSyncCallback | INTR_LIBETC_3_7.OBJ:VSyncCallback | PSY-Q 3.7 |
| `80086148` | `80086100` | `80086378` | `8008641C` | VSyncCallbacks | INTR_LIBETC_3_3.OBJ:VSyncCallbacks | PSY-Q 3.3 |
| `80086178` | `80086130` | `800863A8` | `8008644C` | StopCallback | INTR_LIBETC_3_3.OBJ:StopCallback | PSY-Q 3.3 |
| `800861A8` | `80086160` | `800863D8` | `8008647C` | RestartCallback | INTR_LIBETC_3_3.OBJ:RestartCallback | PSY-Q 3.3 |
| `800861D8` | `80086190` | `80086408` | `800864AC` | CheckCallback | INTR_LIBETC_2_6.OBJ:CheckCallback | PSY-Q 2.6 |
| `800861E8` | `800861A0` | `80086418` | `800864BC` | GetIntrMask | INTR_LIBETC_3_3.OBJ:GetIntrMask | PSY-Q 3.3 |
| `80086200` | `800861B8` | `80086430` | `800864D4` | SetIntrMask | INTR_LIBETC_3_3.OBJ:SetIntrMask | PSY-Q 3.3 |
| `8008621C` | `800861D4` | `8008644C` | `800864F0` | startIntr | INTR_LIBETC_3_7.OBJ:startIntr | PSY-Q 3.7 |
| `800862F8` | `800862B0` | `80086528` | `800865CC` | trapIntr | INTR_LIBETC_3_7.OBJ:trapIntr | PSY-Q 3.7 |
| `800864E0` | `80086498` | `80086710` | `800867B4` | setIntr | INTR_LIBETC_3_7.OBJ:setIntr | PSY-Q 3.7 |
| `80086634` | `800865EC` | `80086864` | `80086908` | stopIntr | INTR_LIBETC_3_5.OBJ:stopIntr | PSY-Q 3.5 |
| `800866E0` | `80086698` | `80086910` | `800869B4` | restartIntr | INTR_LIBETC_3_7.OBJ:restartIntr | PSY-Q 3.7 |
| `80086768` | `80086720` | `80086998` | `80086A3C` | memclr | INTR_DMA_LIBETC_3_3.OBJ:memclr | PSY-Q 3.3 |
| `80086794` | `8008674C` | `800869C4` | `80086A68` | startIntrVSync | INTR_VB_LIBETC_3_7.OBJ:startIntrVSync | PSY-Q 3.7 |
| `800867EC` | `800867A4` | `80086A1C` | `80086AC0` | trapIntrVSync | INTR_VB_LIBETC_3_7.OBJ:trapIntrVSync | PSY-Q 3.7 |
| `80086864` | `8008681C` | `80086A94` | `80086B38` | setIntrVSync | INTR_VB_LIBETC_3_3.OBJ:setIntrVSync | PSY-Q 3.3 |
| `80086890` | `80086848` | `80086AC0` | `80086B64` | memclr | INTR_DMA_LIBETC_3_3.OBJ:memclr | PSY-Q 3.3 |
| `800868BC` | `80086874` | `80086AEC` | `80086B90` | startIntrDMA | INTR_DMA_LIBETC_3_7.OBJ:startIntrDMA | PSY-Q 3.7 |
| `8008690C` | `800868C4` | `80086B3C` | `80086BE0` | trapIntrDMA | INTR_DMA_LIBETC_3_7.OBJ:trapIntrDMA | PSY-Q 3.7 |
| `80086A90` | `80086A48` | `80086CC0` | `80086D64` | setIntrDMA | INTR_DMA_LIBETC_3_7.OBJ:setIntrDMA | PSY-Q 3.7 |
| `80086B38` | `80086AF0` | `80086D68` | `80086E0C` | memclr | INTR_DMA_LIBETC_3_3.OBJ:memclr | PSY-Q 3.3 |
| `80086B64` | `80086B1C` | `80086D94` | `80086E38` | SetVideoMode | VMODE_LIBETC_3_3.OBJ:SetVideoMode | PSY-Q 3.3 |
| `80086B7C` | `80086B34` | `80086DAC` | `80086E50` | GetVideoMode | VMODE_LIBETC_3_3.OBJ:GetVideoMode | PSY-Q 3.3 |
| `80086B8C` | `80086B44` | `80086DBC` | `80086E60` | StSetRing | CDROM_LIBCD_3_3.OBJ:StSetRing | PSY-Q 3.3 |
| `80086BBC` | `80086B74` | `80086DEC` | `80086E90` | StClearRing | C_002_LIBCD_3_3.OBJ:StClearRing | PSY-Q 3.3 |
| `80086C1C` | `80086BD4` | `80086E4C` | `80086EF0` | StUnSetRing | C_003_LIBCD_4_0.OBJ:StUnSetRing | PSY-Q 4.0 |
| `80086CA0` | `80086C58` | `80086ED0` | `80086F74` | CdStatus | SYS_LIBCD_3_3.OBJ:CdStatus | PSY-Q 3.3 |
| `80086CB0` | `80086C68` | `80086EE0` | `80086F84` | CdMode | SYS_LIBCD_3_5.OBJ:CdMode | PSY-Q 3.5 |
| `80086CC0` | `80086C78` | `80086EF0` | `80086F94` | CdLastCom | SYS_LIBCD_3_3.OBJ:CdLastCom | PSY-Q 3.3 |
| `80086CD0` | `80086C88` | `80086F00` | `80086FA4` | CdLastPos | SYS_LIBCD_3_5.OBJ:CdLastPos | PSY-Q 3.5 |
| `80086CE0` | `80086C98` | `80086F10` | `80086FB4` | CdReset | SYS_LIBCD_3_7.OBJ:CdReset | PSY-Q 3.7 |
| `80086D4C` | `80086D04` | `80086F7C` | `80087020` | CdFlush | SYS_LIBCD_3_3.OBJ:CdFlush | PSY-Q 3.3 |
| `80086D6C` | `80086D24` | `80086F9C` | `80087040` | CdSetDebug | SYS_LIBCD_2_6.OBJ:CdSetDebug | PSY-Q 2.6 |
| `80086D84` | `80086D3C` | `80086FB4` | `80087058` | CdComstr | SYS_LIBCD_3_5_2.OBJ:CdComstr | PSY-Q 3.5.2 |
| `80086DB8` | `80086D70` | `80086FE8` | `8008708C` | CdIntstr | SYS_LIBCD_3_5_2.OBJ:CdIntstr | PSY-Q 3.5.2 |
| `80086DEC` | `80086DA4` | `8008701C` | `800870C0` | CdSync | SYS_LIBCD_3_3.OBJ:CdSync | PSY-Q 3.3 |
| `80086E0C` | `80086DC4` | `8008703C` | `800870E0` | CdReady | SYS_LIBCD_3_3.OBJ:CdReady | PSY-Q 3.3 |
| `80086E2C` | `80086DE4` | `8008705C` | `80087100` | CdSyncCallback | SYS_LIBCD_2_6.OBJ:CdSyncCallback | PSY-Q 2.6 |
| `80086E44` | `80086DFC` | `80087074` | `80087118` | CdReadyCallback | SYS_LIBCD_2_6.OBJ:CdReadyCallback | PSY-Q 2.6 |
| `80086E5C` | `80086E14` | `8008708C` | `80087130` | CdControl | SYS_LIBCD_3_7.OBJ:CdControl | PSY-Q 3.7 |
| `80086F94` | `80086F4C` | `800871C4` | `80087268` | CdControlF | SYS_LIBCD_3_7.OBJ:CdControlF | PSY-Q 3.7 |
| `800870C0` | `80087078` | `800872F0` | `80087394` | CdControlB | SYS_LIBCD_3_7.OBJ:CdControlB | PSY-Q 3.7 |
| `80087204` | `800871BC` | `80087434` | `800874D8` | CdMix | SYS_LIBCD_3_7.OBJ:CdMix | PSY-Q 3.7 |
| `80087224` | `800871DC` | `80087454` | `800874F8` | CdGetSector | SYS_LIBCD_2_6.OBJ:CdGetSector | PSY-Q 2.6 |
| `80087244` | `800871FC` | `80087474` | `80087518` | CdGetSector2 | SYS_LIBCD_4_0.OBJ:CdGetSector2 | PSY-Q 4.0 |
| `80087264` | `8008721C` | `80087494` | `80087538` | CdDataCallback | SYS_LIBCD_3_7.OBJ:CdDataCallback | PSY-Q 3.7 |
| `80087288` | `80087240` | `800874B8` | `8008755C` | CdDataSync | SYS_LIBCD_3_3.OBJ:CdDataSync | PSY-Q 3.3 |
| `800872A8` | `80087260` | `800874D8` | `8008757C` | CdIntToPos | SYS_LIBCD_3_7.OBJ:CdIntToPos | PSY-Q 3.7 |
| `800873AC` | `80087364` | `800875DC` | `80087680` | CdPosToInt | CDSYS.OBJ:CdPosToInt | stock(all versions identical) |
| `8008742C` | `800873E4` | `8008765C` | `80087700` | getintr | BIOS_LIBCD_3_7.OBJ:getintr | PSY-Q 3.7 |
| `800879B4` | `8008796C` | `80087BE4` | `80087C88` | CD_sync | BIOS_LIBCD_3_7.OBJ:CD_sync | PSY-Q 3.7 |
| `80087C34` | `80087BEC` | `80087E64` | `80087F08` | CD_ready | BIOS_LIBCD_3_7.OBJ:CD_ready | PSY-Q 3.7 |
| `80087F00` | `80087EB8` | `80088130` | `800881D4` | CD_cw | BIOS_LIBCD_3_7.OBJ:CD_cw | PSY-Q 3.7 |
| `8008831C` | `800882D4` | `8008854C` | `800885F0` | CD_vol | BIOS_1.OBJ:CD_vol | stock(all versions identical) |
| `800883A4` | `8008835C` | `800885D4` | `80088678` | CD_flush | BIOS_LIBCD_3_7.OBJ:CD_flush | PSY-Q 3.7 |
| `80088484` | `8008843C` | `800886B4` | `80088758` | CD_initvol | BIOS_LIBCD_3_7.OBJ:CD_initvol | PSY-Q 3.7 |
| `80088578` | `80088530` | `800887A8` | `8008884C` | CD_initintr | BIOS_LIBCD_3_7.OBJ:CD_initintr | PSY-Q 3.7 |
| `800885C8` | `80088580` | `800887F8` | `8008889C` | CD_init | BIOS_LIBCD_3_7.OBJ:CD_init | PSY-Q 3.7 |
| `800887B4` | `8008876C` | `800889E4` | `80088A88` | CD_datasync | BIOS_LIBCD_3_7.OBJ:CD_datasync | PSY-Q 3.7 |
| `80088920` | `800888D8` | `80088B50` | `80088BF4` | CD_getsector | BIOS_LIBCD_3_7.OBJ:CD_getsector | PSY-Q 3.7 |
| `80088A20` | `800889D8` | `80088C50` | `80088CF4` | CD_getsector2 | BIOS_LIBCD_4_0.OBJ:CD_getsector2 | PSY-Q 4.0 |
| `80088B10` | `80088AC8` | `80088D40` | `80088DE4` | CD_set_test_parmnum | BIOS_LIBCD_2_6.OBJ:CD_set_test_parmnum | PSY-Q 2.6 |
| `80088B20` | `80088AD8` | `80088D50` | `80088DF4` | callback | BIOS_LIBCD_3_7.OBJ:callback | PSY-Q 3.7 |
| `80088C04` | `80088BBC` | `80088E34` | `80088ED8` | StSetStream | C_005_LIBCD_3_7.OBJ:StSetStream | PSY-Q 3.7 |
| `80088C8C` | `80088C44` | `80088EBC` | `80088F60` | StFreeRing | C_007_LIBCD_3_7.OBJ:StFreeRing | PSY-Q 3.7 |
| `80088D44` | `80088CFC` | `80088F74` | `80089018` | init_ring_status | C_008_LIBCD_3_7.OBJ:init_ring_status | PSY-Q 3.7 |
| `80088D80` | `80088D38` | `80088FB0` | `80089054` | StGetNext | C_009_LIBCD_3_7.OBJ:StGetNext | PSY-Q 3.7 |
| `80088E44` | `80088DFC` | `80089074` | `80089118` | StSetMask | CDROM_LIBCD_2_6.OBJ:StSetMask | PSY-Q 2.6 |
| `80088E64` | `80088E1C` | `80089094` | `80089138` | StCdInterrupt | C_011_LIBCD_3_7.OBJ:StCdInterrupt | PSY-Q 3.7 |
| `800897D4` | `8008978C` | `80089A04` | `80089AA8` | mem2mem | C_011_LIBCD_3_3.OBJ:mem2mem | PSY-Q 3.3 |
| `80089808` | `800897C0` | `80089A38` | `80089ADC` | dma_execute | C_011_LIBCD_3_7.OBJ:dma_execute | PSY-Q 3.7 |
| `800899C4` | `8008997C` | `80089BF4` | `80089C98` | data_ready_callback | C_004_LIBCD_3_7.OBJ:data_ready_callback | PSY-Q 3.7 |
| `80089A54` | `80089A0C` | `80089C84` | `80089D28` | StGetBackloc | C_004_LIBCD_3_5.OBJ:StGetBackloc | PSY-Q 3.5 |
| `80089AB4` | `80089A6C` | `80089CE4` | `80089D88` | CQ_clear_queue | DSSYS_2_LIBDS_4_0.OBJ:CQ_clear_queue | PSY-Q 4.0 |
| `80089AE4` | `80089A9C` | `80089D14` | `80089DB8` | CQ_delete_command | DSSYS_2_LIBDS_4_0.OBJ:CQ_delete_command | PSY-Q 4.0 |
| `80089BD4` | `80089B8C` | `80089E04` | `80089EA8` | CQ_last_queue | DSSYS_2_LIBDS_4_0.OBJ:CQ_last_queue | PSY-Q 4.0 |
| `80089C2C` | `80089BE4` | `80089E5C` | `80089F00` | CQ_error_flush | DSSYS_2_LIBDS_4_0.OBJ:CQ_error_flush | PSY-Q 4.0 |
| `80089DE0` | `80089D98` | `8008A010` | `8008A0B4` | CQ_execute | DSSYS_2_LIBDS_4_0.OBJ:CQ_execute | PSY-Q 4.0 |
| `80089E58` | `80089E10` | `8008A088` | `8008A12C` | CQ_sync_system | DSSYS_2_LIBDS_4_0.OBJ:CQ_sync_system | PSY-Q 4.0 |
| `8008A080` | `8008A038` | `8008A2B0` | `8008A354` | CQ_add_result | DSSYS_2_LIBDS_4_0.OBJ:CQ_add_result | PSY-Q 4.0 |
| `8008A110` | `8008A0C8` | `8008A340` | `8008A3E4` | DsInit | DSSYS_2_LIBDS_4_0.OBJ:DsInit | PSY-Q 4.0 |
| `8008A254` | `8008A20C` | `8008A484` | `8008A528` | DsReset | DSSYS_2_LIBDS_4_0.OBJ:DsReset | PSY-Q 4.0 |
| `8008A360` | `8008A318` | `8008A590` | `8008A634` | DsClose | D2_001.OBJ:DsClose | stock(all versions identical) |
| `8008A380` | `8008A338` | `8008A5B0` | `8008A654` | DsCommand | DSSYS_2_LIBDS_4_0.OBJ:DsCommand | PSY-Q 4.0 |
| `8008A5A8` | `8008A560` | `8008A7D8` | `8008A87C` | DsPacket | DSSYS_2_LIBDS_4_0.OBJ:DsPacket | PSY-Q 4.0 |

### SDK `8008A8C4` to `8008DE24` (disc 1 en-us)

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `8008A8C4` | `8008A87C` | `8008AAF4` | `8008AB98` | DsSync | DSSYS_2_LIBDS_4_0.OBJ:DsSync | PSY-Q 4.0 |
| `8008AAC4` | `8008AA7C` | `8008ACF4` | `8008AD98` | DsReady | DSSYS_2_LIBDS_4_0.OBJ:DsReady | PSY-Q 4.0 |
| `8008AB74` | `8008AB2C` | `8008ADA4` | `8008AE48` | DsFlush | DSSYS_2_LIBDS_4_0.OBJ:DsFlush | PSY-Q 4.0 |
| `8008AC04` | `8008ABBC` | `8008AE34` | `8008AED8` | DsSystemStatus | DSSYS_2_LIBDS_4_0.OBJ:DsSystemStatus | PSY-Q 4.0 |
| `8008AC54` | `8008AC0C` | `8008AE84` | `8008AF28` | DsQueueLen | DSSYS_2_LIBDS_4_0.OBJ:DsQueueLen | PSY-Q 4.0 |
| `8008AC64` | `8008AC1C` | `8008AE94` | `8008AF38` | DsStatus | D2_002.OBJ:DsStatus | stock(all versions identical) |
| `8008AC84` | `8008AC3C` | `8008AEB4` | `8008AF58` | DsShellOpen | D2_003.OBJ:DsShellOpen | stock(all versions identical) |
| `8008ACA4` | `8008AC5C` | `8008AED4` | `8008AF78` | DsLastCom | D2_004.OBJ:DsLastCom | stock(all versions identical) |
| `8008ACC4` | `8008AC7C` | `8008AEF4` | `8008AF98` | CQ_vsync_system | DSSYS_2_LIBDS_4_0.OBJ:CQ_vsync_system | PSY-Q 4.0 |
| `8008AD6C` | `8008AD24` | `8008AF9C` | `8008B040` | CQ_ready_system | DSSYS_2_LIBDS_4_0.OBJ:CQ_ready_system | PSY-Q 4.0 |
| `8008AE68` | `8008AE20` | `8008B098` | `8008B13C` | DS_init | DSSYS_1_LIBDS_4_0.OBJ:DS_init | PSY-Q 4.0 |
| `8008AF04` | `8008AEBC` | `8008B134` | `8008B1D8` | DS_reset_members | DSSYS_1_LIBDS_4_0.OBJ:DS_reset_members | PSY-Q 4.0 |
| `8008B014` | `8008AFCC` | `8008B244` | `8008B2E8` | DS_close | DSSYS_1_LIBDS_4_0.OBJ:DS_close | PSY-Q 4.0 |
| `8008B058` | `8008B010` | `8008B288` | `8008B32C` | DS_cw | DSSYS_1_LIBDS_4_0.OBJ:DS_cw | PSY-Q 4.0 |
| `8008B0DC` | `8008B094` | `8008B30C` | `8008B3B0` | DS_vsync_callback | DSSYS_1_LIBDS_4_0.OBJ:DS_vsync_callback | PSY-Q 4.0 |
| `8008B0EC` | `8008B0A4` | `8008B31C` | `8008B3C0` | DS_sync_callback | DSSYS_1_LIBDS_4_0.OBJ:DS_sync_callback | PSY-Q 4.0 |
| `8008B0FC` | `8008B0B4` | `8008B32C` | `8008B3D0` | DS_ready_callback | DSSYS_1_LIBDS_4_0.OBJ:DS_ready_callback | PSY-Q 4.0 |
| `8008B10C` | `8008B0C4` | `8008B33C` | `8008B3E0` | DS_system_status | DSSYS_1_LIBDS_4_0.OBJ:DS_system_status | PSY-Q 4.0 |
| `8008B124` | `8008B0DC` | `8008B354` | `8008B3F8` | DS_lastcom | DSSYS_1_LIBDS_4_0.OBJ:DS_lastcom | PSY-Q 4.0 |
| `8008B134` | `8008B0EC` | `8008B364` | `8008B408` | DS_lastmode | DSSYS_1_LIBDS_4_0.OBJ:DS_lastmode | PSY-Q 4.0 |
| `8008B144` | `8008B0FC` | `8008B374` | `8008B418` | DS_lastpos | DSSYS_1_LIBDS_4_0.OBJ:DS_lastpos | PSY-Q 4.0 |
| `8008B154` | `8008B10C` | `8008B384` | `8008B428` | DS_lastseek | DSSYS_1_LIBDS_4_0.OBJ:DS_lastseek | PSY-Q 4.0 |
| `8008B164` | `8008B11C` | `8008B394` | `8008B438` | DS_lastread | DSSYS_1_LIBDS_4_0.OBJ:DS_lastread | PSY-Q 4.0 |
| `8008B174` | `8008B12C` | `8008B3A4` | `8008B448` | DS_status | DSSYS_1_LIBDS_4_0.OBJ:DS_status | PSY-Q 4.0 |
| `8008B184` | `8008B13C` | `8008B3B4` | `8008B458` | DS_sync | DSSYS_1_LIBDS_4_0.OBJ:DS_sync | PSY-Q 4.0 |
| `8008B1A8` | `8008B160` | `8008B3D8` | `8008B47C` | DS_ready | DSSYS_1_LIBDS_4_0.OBJ:DS_ready | PSY-Q 4.0 |
| `8008B1CC` | `8008B184` | `8008B3FC` | `8008B4A0` | DS_shell_open | DSSYS_1_LIBDS_4_0.OBJ:DS_shell_open | PSY-Q 4.0 |
| `8008B1DC` | `8008B194` | `8008B40C` | `8008B4B0` | DS_cw_root | DSSYS_1_LIBDS_4_0.OBJ:DS_cw_root | PSY-Q 4.0 |
| `8008B2FC` | `8008B2B4` | `8008B52C` | `8008B5D0` | DS_vsync_system | DSSYS_1_LIBDS_4_0.OBJ:DS_vsync_system | PSY-Q 4.0 |
| `8008B5EC` | `8008B5A4` | `8008B81C` | `8008B8C0` | DS_sync_system | DSSYS_1_LIBDS_4_0.OBJ:DS_sync_system | PSY-Q 4.0 |
| `8008B6E0` | `8008B698` | `8008B910` | `8008B9B4` | DS_sync_for_user | DSSYS_1_LIBDS_4_0.OBJ:DS_sync_for_user | PSY-Q 4.0 |
| `8008B8D8` | `8008B890` | `8008BB08` | `8008BBAC` | DS_sync_for_system | DSSYS_1_LIBDS_4_0.OBJ:DS_sync_for_system | PSY-Q 4.0 |
| `8008BA60` | `8008BA18` | `8008BC90` | `8008BD34` | DS_sync_for_void | DSSYS_1_LIBDS_4_0.OBJ:DS_sync_for_void | PSY-Q 4.0 |
| `8008BB70` | `8008BB28` | `8008BDA0` | `8008BE44` | DS_ready_system | DSSYS_1_LIBDS_4_0.OBJ:DS_ready_system | PSY-Q 4.0 |
| `8008BC3C` | `8008BBF4` | `8008BE6C` | `8008BF10` | DS_scan_result | DSSYS_1_LIBDS_4_0.OBJ:DS_scan_result | PSY-Q 4.0 |
| `8008BCBC` | `8008BC74` | `8008BEEC` | `8008BF90` | DS_stop | DSSYS_1_LIBDS_4_0.OBJ:DS_stop | PSY-Q 4.0 |
| `8008BD1C` | `8008BCD4` | `8008BF4C` | `8008BFF0` | DS_restart | DSSYS_1_LIBDS_4_0.OBJ:DS_restart | PSY-Q 4.0 |
| `8008BD30` | `8008BCE8` | `8008BF60` | `8008C004` | DS_system_active | DSSYS_1_LIBDS_4_0.OBJ:DS_system_active | PSY-Q 4.0 |
| `8008BD40` | `8008BCF8` | `8008BF70` | `8008C014` | parcpy | DSSYS_1_LIBDS_4_0.OBJ:parcpy | PSY-Q 4.0 |
| `8008BD88` | `8008BD40` | `8008BFB8` | `8008C05C` | rescpy | DSSYS_1_LIBDS_4_0.OBJ:rescpy | PSY-Q 4.0 |
| `8008BDD0` | `8008BD88` | `8008C000` | `8008C0A4` | tipDsSystem | DSSYS_1_LIBDS_4_0.OBJ:tipDsSystem | PSY-Q 4.0 |
| `8008BEBC` | `8008BE74` | `8008C0EC` | `8008C190` | DsMix | DSSYS_3_LIBDS_4_0.OBJ:DsMix | PSY-Q 4.0 |
| `8008BEDC` | `8008BE94` | `8008C10C` | `8008C1B0` | DsGetSector | D3_002.OBJ:DsGetSector | stock(all versions identical) |
| `8008BEFC` | `8008BEB4` | `8008C12C` | `8008C1D0` | DsGetSector2 | D3_003.OBJ:DsGetSector2 | stock(all versions identical) |
| `8008BF1C` | `8008BED4` | `8008C14C` | `8008C1F0` | DsDataSync | D3_004.OBJ:DsDataSync | stock(all versions identical) |
| `8008BF3C` | `8008BEF4` | `8008C16C` | `8008C210` | DsIntToPos | DSSYS_3_LIBDS_4_0.OBJ:DsIntToPos | PSY-Q 4.0 |
| `8008C040` | `8008BFF8` | `8008C270` | `8008C314` | DsPosToInt | D3_006.OBJ:DsPosToInt | stock(all versions identical) |
| `8008C0C0` | `8008C078` | `8008C2F0` | `8008C394` | DsSetDebug | DSSYS_3_LIBDS_4_0.OBJ:DsSetDebug | PSY-Q 4.0 |
| `8008C0D8` | `8008C090` | `8008C308` | `8008C3AC` | DsLastPos | DSSYS_3_LIBDS_4_0.OBJ:DsLastPos | PSY-Q 4.0 |
| `8008C130` | `8008C0E8` | `8008C360` | `8008C404` | DsControlF | DSSYS_4_LIBDS_4_0.OBJ:DsControlF | PSY-Q 4.0 |
| `8008C158` | `8008C110` | `8008C388` | `8008C42C` | DsControl | DSSYS_4_LIBDS_4_0.OBJ:DsControl | PSY-Q 4.0 |
| `8008C1C4` | `8008C17C` | `8008C3F4` | `8008C498` | DsControlB | DSSYS_4_LIBDS_4_0.OBJ:DsControlB | PSY-Q 4.0 |
| `8008C230` | `8008C1E8` | `8008C460` | `8008C504` | DsRead | DSREAD_LIBDS_4_0.OBJ:DsRead | PSY-Q 4.0 |
| `8008C340` | `8008C2F8` | `8008C570` | `8008C614` | DS_read_cbsync | DSREAD_LIBDS_4_0.OBJ:DS_read_cbsync | PSY-Q 4.0 |
| `8008C374` | `8008C32C` | `8008C5A4` | `8008C648` | DS_read_cbready | DSREAD_LIBDS_4_0.OBJ:DS_read_cbready | PSY-Q 4.0 |
| `8008C534` | `8008C4EC` | `8008C764` | `8008C808` | DS_read_cbdata | DSREAD_LIBDS_4_0.OBJ:DS_read_cbdata | PSY-Q 4.0 |
| `8008C628` | `8008C5E0` | `8008C858` | `8008C8FC` | DsReadSync | DSREAD_LIBDS_4_0.OBJ:DsReadSync | PSY-Q 4.0 |
| `8008C69C` | `8008C654` | `8008C8CC` | `8008C970` | DsReadCallback | DSREAD_LIBDS_4_0.OBJ:DsReadCallback | PSY-Q 4.0 |
| `8008C6B4` | `8008C66C` | `8008C8E4` | `8008C988` | DsReadBreak | DSREAD_LIBDS_4_0.OBJ:DsReadBreak | PSY-Q 4.0 |
| `8008C730` | `8008C6E8` | `8008C960` | `8008CA04` | DsReadMode | DSREAD_LIBDS_4_0.OBJ:DsReadMode | PSY-Q 4.0 |
| `8008C74C` | `8008C704` | `8008C97C` | `8008CA20` | DsRead2 | DSREAD2_LIBDS_4_0.OBJ:DsRead2 | PSY-Q 4.0 |
| `8008C82C` | `8008C7E4` | `8008CA5C` | `8008CB00` | atol | ATOI_1.OBJ:atol | stock(all versions identical) |
| `8008C84C` | `8008C804` | `8008CA7C` | `8008CB20` | DsStartReadySystem | DSREADY_LIBDS_4_0.OBJ:DsStartReadySystem | PSY-Q 4.0 |
| `8008C8D8` | `8008C890` | `8008CB08` | `8008CBAC` | DsEndReadySystem | DSREADY_LIBDS_4_0.OBJ:DsEndReadySystem | PSY-Q 4.0 |
| `8008C938` | `8008C8F0` | `8008CB68` | `8008CC0C` | ER_cbready | DSREADY_LIBDS_4_0.OBJ:ER_cbready | PSY-Q 4.0 |
| `8008CBC4` | `8008CB7C` | `8008CDF4` | `8008CE98` | ER_retry | DSREADY_LIBDS_4_0.OBJ:ER_retry | PSY-Q 4.0 |
| `8008CC44` | `8008CBFC` | `8008CE74` | `8008CF18` | ER_cbsync | DSREADY_LIBDS_4_0.OBJ:ER_cbsync | PSY-Q 4.0 |
| `8008CC78` | `8008CC30` | `8008CEA8` | `8008CF4C` | DsSyncCallback | DSCB_LIBDS_4_0.OBJ:DsSyncCallback | PSY-Q 4.0 |
| `8008CC8C` | `8008CC44` | `8008CEBC` | `8008CF60` | DsReadyCallback | DSCB_LIBDS_4_0.OBJ:DsReadyCallback | PSY-Q 4.0 |
| `8008CCA0` | `8008CC58` | `8008CED0` | `8008CF74` | DsDataCallback | DSCB_LIBDS_4_0.OBJ:DsDataCallback | PSY-Q 4.0 |
| `8008CCC4` | `8008CC7C` | `8008CEF4` | `8008CF98` | rsin | GEO_00_LIBGTE_3_5.OBJ:rsin | PSY-Q 3.5 |
| `8008CD00` | `8008CCB8` | `8008CF30` | `8008CFD4` | sin_1 | GEO_00_LIBGTE_3_7.OBJ:sin_1 | PSY-Q 3.7 |
| `8008CD90` | `8008CD48` | `8008CFC0` | `8008D064` | rcos | GEO_01_LIBGTE_3_7.OBJ:rcos | PSY-Q 3.7 |
| `8008CE30` | `8008CDE8` | `8008D060` | `8008D104` | MatrixNormal_0 | GEO_03_LIBGTE_3_7.OBJ:MatrixNormal_0 | PSY-Q 3.7 |
| `8008CF50` | `8008CF08` | `8008D180` | `8008D224` | MatrixNormal_1 | GEO_03_LIBGTE_3_7.OBJ:MatrixNormal_1 | PSY-Q 3.7 |
| `8008D070` | `8008D028` | `8008D2A0` | `8008D344` | MatrixNormal_2 | GEO_03_LIBGTE_3_7.OBJ:MatrixNormal_2 | PSY-Q 3.7 |
| `8008D190` | `8008D148` | `8008D3C0` | `8008D464` | catan | COR_06_LIBGTE_3_7.OBJ:catan | PSY-Q 3.7 |
| `8008D264` | `8008D21C` | `8008D494` | `8008D538` | (+0xd4 within catan) | MSC00_LIBGTE_4_0.OBJ | PSY-Q 4.0 |
| `8008D26C` | `8008D224` | `8008D49C` | `8008D540` | InitGeom | MSC00_LIBGTE_3_6.OBJ:InitGeom | PSY-Q 3.6 |
| `8008D2F4` | `8008D2AC` | `8008D524` | `8008D5C8` | SquareRoot0 | MSC01_LIBGTE_3_5.OBJ:SquareRoot0 | PSY-Q 3.5 |
| `8008D384` | `8008D33C` | `8008D5B4` | `8008D658` | InvSquareRoot | MSC.OBJ:InvSquareRoot | stock(all versions identical) |
| `8008D410` | `8008D3C8` | `8008D640` | `8008D6E4` | VectorNormalS | MSC02_LIBGTE_3_3.OBJ:VectorNormalS | PSY-Q 3.3 |
| `8008D424` | `8008D3DC` | `8008D654` | `8008D6F8` | VectorNormal | MSC02_LIBGTE_3_3.OBJ:VectorNormal | PSY-Q 3.3 |
| `8008D450` | `8008D408` | `8008D680` | `8008D724` | VectorNormalSS | MSC02_LIBGTE_3_3.OBJ:VectorNormalSS | PSY-Q 3.3 |
| `8008D53C` | `8008D4F4` | `8008D76C` | `8008D810` | MatrixNormal | MSC02_LIBGTE_3_3.OBJ:MatrixNormal | PSY-Q 3.3 |
| `8008D624` | `8008D5DC` | `8008D854` | `8008D8F8` | SquareRoot12 | MSC09_LIBGTE_3_5.OBJ:SquareRoot12 | PSY-Q 3.5 |
| `8008D6C4` | `8008D67C` | `8008D8F4` | `8008D998` | MulMatrix0 | MTX_000_LIBGTE_3_6.OBJ:MulMatrix0 | PSY-Q 3.6 |
| `8008D7D4` | `8008D78C` | `8008DA04` | `8008DAA8` | ApplyMatrixLV | MTX_00.OBJ:ApplyMatrixLV | stock(all versions identical) |
| `8008D934` | `8008D8EC` | `8008DB64` | `8008DC08` | MulMatrix | MTX_03_LIBGTE_3_5.OBJ:MulMatrix | PSY-Q 3.5 |
| `8008DA44` | `8008D9FC` | `8008DC74` | `8008DD18` | MulMatrix2 | MTX_04_LIBGTE_3_5.OBJ:MulMatrix2 | PSY-Q 3.5 |
| `8008DB54` | `8008DB0C` | `8008DD84` | `8008DE28` | ApplyMatrix | MTX_05_LIBGTE_3_5.OBJ:ApplyMatrix | PSY-Q 3.5 |
| `8008DBA4` | `8008DB5C` | `8008DDD4` | `8008DE78` | ApplyMatrixSV | MTX_06_LIBGTE_3_5.OBJ:ApplyMatrixSV | PSY-Q 3.5 |
| `8008DC04` | `8008DBBC` | `8008DE34` | `8008DED8` | ScaleMatrix | MTX_08_LIBGTE_3_5.OBJ:ScaleMatrix | PSY-Q 3.5 |
| `8008DD34` | `8008DCEC` | `8008DF64` | `8008E008` | SetRotMatrix | GTE_FUN.OBJ:SetRotMatrix | stock(all versions identical) |
| `8008DD64` | `8008DD1C` | `8008DF94` | `8008E038` | SetLightMatrix | GTE_FUN.OBJ:SetLightMatrix | stock(all versions identical) |
| `8008DD94` | `8008DD4C` | `8008DFC4` | `8008E068` | SetColorMatrix | GTE_FUN.OBJ:SetColorMatrix | stock(all versions identical) |
| `8008DDC4` | `8008DD7C` | `8008DFF4` | `8008E098` | SetTransMatrix | GTE_FUN.OBJ:SetTransMatrix | stock(all versions identical) |
| `8008DDE4` | `8008DD9C` | `8008E014` | `8008E0B8` | SetBackColor | GTE_FUN.OBJ:SetBackColor | stock(all versions identical) |
| `8008DE04` | `8008DDBC` | `8008E034` | `8008E0D8` | SetGeomOffset | REG12_LIBGTE_3_5.OBJ:SetGeomOffset | PSY-Q 3.5 |
| `8008DE24` | `8008DDDC` | `8008E054` | `8008E0F8` | SetGeomScreen | REG13_LIBGTE_3_5.OBJ:SetGeomScreen | PSY-Q 3.5 |

### SDK `8008DE34` to `8009123C` (disc 1 en-us)

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `8008DE34` | `8008DDEC` | `8008E064` | `8008E108` | LightColor | SMP_00_LIBGTE_3_3.OBJ:LightColor | PSY-Q 3.3 |
| `8008DE5C` | `8008DE14` | `8008E08C` | `8008E130` | DpqColorLight | SMP_00_LIBGTE_3_3.OBJ:DpqColorLight | PSY-Q 3.3 |
| `8008DE84` | `8008DE3C` | `8008E0B4` | `8008E158` | DpqColor3 | SMP_00_LIBGTE_3_3.OBJ:DpqColor3 | PSY-Q 3.3 |
| `8008DEC0` | `8008DE78` | `8008E0F0` | `8008E194` | Intpl | SMP_00_LIBGTE_3_3.OBJ:Intpl | PSY-Q 3.3 |
| `8008DEE4` | `8008DE9C` | `8008E114` | `8008E1B8` | Square12 | SMP_00_LIBGTE_3_3.OBJ:Square12 | PSY-Q 3.3 |
| `8008DF0C` | `8008DEC4` | `8008E13C` | `8008E1E0` | Square0 | SMP_00_LIBGTE_3_3.OBJ:Square0 | PSY-Q 3.3 |
| `8008DF34` | `8008DEEC` | `8008E164` | `8008E208` | AverageZ3 | SMP_00_7.OBJ:AverageZ3 | stock(all versions identical) |
| `8008DF54` | `8008DF0C` | `8008E184` | `8008E228` | AverageZ4 | SMP_00_LIBGTE_3_3.OBJ:AverageZ4 | PSY-Q 3.3 |
| `8008DF78` | `8008DF30` | `8008E1A8` | `8008E24C` | OuterProduct12 | SMP_00_LIBGTE_3_3.OBJ:OuterProduct12 | PSY-Q 3.3 |
| `8008DFD0` | `8008DF88` | `8008E200` | `8008E2A4` | OuterProduct0 | SMP_00_LIBGTE_3_3.OBJ:OuterProduct0 | PSY-Q 3.3 |
| `8008E028` | `8008DFE0` | `8008E258` | `8008E2FC` | Lzc | SMP_00_LIBGTE_3_3.OBJ:Lzc | PSY-Q 3.3 |
| `8008E044` | `8008DFFC` | `8008E274` | `8008E318` | RotTransPers | SMP_02_LIBGTE_3_5.OBJ:RotTransPers | PSY-Q 3.5 |
| `8008E074` | `8008E02C` | `8008E2A4` | `8008E348` | RotTransPers3 | SMP_03_LIBGTE_3_5.OBJ:RotTransPers3 | PSY-Q 3.5 |
| `8008E0D4` | `8008E08C` | `8008E304` | `8008E3A8` | RotAverage3 | CMB_01_LIBGTE_3_3.OBJ:RotAverage3 | PSY-Q 3.3 |
| `8008E134` | `8008E0EC` | `8008E364` | `8008E408` | RotAverage4 | CMB_02_LIBGTE_3_3.OBJ:RotAverage4 | PSY-Q 3.3 |
| `8008E1B4` | `8008E16C` | `8008E3E4` | `8008E488` | TransposeMatrix | FGO_00_LIBGTE_4_0.OBJ:TransposeMatrix | PSY-Q 4.0 |
| `8008E1F4` | `8008E1AC` | `8008E424` | `8008E4C8` | RotMatrix | FGO_01_LIBGTE_3_3.OBJ:RotMatrix | PSY-Q 3.3 |
| `8008E484` | `8008E43C` | `8008E6B4` | `8008E758` | RotMatrixYXZ | FGO_02_LIBGTE_3_3.OBJ:RotMatrixYXZ | PSY-Q 3.3 |
| `8008E714` | `8008E6CC` | `8008E944` | `8008E9E8` | RotMatrixX | FGO_04_LIBGTE_3_3.OBJ:RotMatrixX | PSY-Q 3.3 |
| `8008E8B4` | `8008E86C` | `8008EAE4` | `8008EB88` | RotMatrixY | FGO_05_LIBGTE_3_3.OBJ:RotMatrixY | PSY-Q 3.3 |
| `8008EA54` | `8008EA0C` | `8008EC84` | `8008ED28` | RotMatrixZ | FGO_06_LIBGTE_3_3.OBJ:RotMatrixZ | PSY-Q 3.3 |
| `8008EBF4` | `8008EBAC` | `8008EE24` | `8008EEC8` | DivideGT3 | DVGT3_04_LIBGTE_3_3.OBJ:DivideGT3 | PSY-Q 3.3 |
| `8008EDCC` | `8008ED84` | `8008EFFC` | `8008F0A0` | ReadSZfifo3 | REG04_LIBGTE_3_5.OBJ:ReadSZfifo3 | PSY-Q 3.5 |
| `8008EDEC` | `8008EDA4` | `8008F01C` | `8008F0C0` | RotAverageNclip3 | CMB_06_LIBGTE_3_3.OBJ:RotAverageNclip3 | PSY-Q 3.3 |
| `8008EE7C` | `8008EE34` | `8008F0AC` | `8008F150` | RCpolyGT3 | DIVGT3A_LIBGTE_2_6.OBJ:RCpolyGT3 | PSY-Q 2.6 |
| `8008EE84` | `8008EE3C` | `8008F0B4` | `8008F158` | RCpolyGT3A | DIVGT3A_LIBGTE_2_6.OBJ:RCpolyGT3A | PSY-Q 2.6 |
| `8008F31C` | `8008F2D4` | `8008F54C` | `8008F5F0` | ratan2 | RATAN_LIBGTE_3_7.OBJ:ratan2 | PSY-Q 3.7 |
| `8008F49C` | `8008F454` | `8008F6CC` | `8008F770` | _patch_gte | PATCHGTE_LIBGTE_3_3.OBJ:_patch_gte | PSY-Q 3.3 |
| `8008F53C` | `8008F4F4` | `8008F76C` | `8008F810` | LoadTPage | EXT_LIBGPU_3_7.OBJ:LoadTPage | PSY-Q 3.7 |
| `8008F628` | `8008F5E0` | `8008F858` | `8008F8FC` | LoadClut | EXT_LIBGPU_3_7.OBJ:LoadClut | PSY-Q 3.7 |
| `8008F690` | `8008F648` | `8008F8C0` | `8008F964` | LoadClut2 | EXT_LIBGPU_3_7.OBJ:LoadClut2 | PSY-Q 3.7 |
| `8008F6F8` | `8008F6B0` | `8008F928` | `8008F9CC` | SetDefDrawEnv | EXT_LIBGPU_4_0.OBJ:SetDefDrawEnv | PSY-Q 4.0 |
| `8008F7B0` | `8008F768` | `8008F9E0` | `8008FA84` | SetDefDispEnv | EXT_BS_4_0_Ver_2.OBJ:SetDefDispEnv | stock(unknown ver) |
| `8008F7EC` | `8008F7A4` | `8008FA1C` | `8008FAC0` | GetTPage | PRIM_LIBGPU_4_0.OBJ:GetTPage | PSY-Q 4.0 |
| `8008F828` | `8008F7E0` | `8008FA58` | `8008FAFC` | GetClut | PRIM_LIBGPU_2_6.OBJ:GetClut | PSY-Q 2.6 |
| `8008F840` | `8008F7F8` | `8008FA70` | `8008FB14` | DumpTPage | PRIM_LIBGPU_4_0.OBJ:DumpTPage | PSY-Q 4.0 |
| `8008F8A0` | `8008F858` | `8008FAD0` | `8008FB74` | DumpClut | P03.OBJ:DumpClut | stock(all versions identical) |
| `8008F8E0` | `8008F898` | `8008FB10` | `8008FBB4` | NextPrim | PRIM_LIBGPU_3_3.OBJ:NextPrim | PSY-Q 3.3 |
| `8008F8FC` | `8008F8B4` | `8008FB2C` | `8008FBD0` | IsEndPrim | PRIM_LIBGPU_3_3.OBJ:IsEndPrim | PSY-Q 3.3 |
| `8008F918` | `8008F8D0` | `8008FB48` | `8008FBEC` | AddPrim | PRIM_LIBGPU_3_3.OBJ:AddPrim | PSY-Q 3.3 |
| `8008F954` | `8008F90C` | `8008FB84` | `8008FC28` | AddPrims | PRIM_LIBGPU_3_3.OBJ:AddPrims | PSY-Q 3.3 |
| `8008F990` | `8008F948` | `8008FBC0` | `8008FC64` | CatPrim | PRIM_LIBGPU_3_3.OBJ:CatPrim | PSY-Q 3.3 |
| `8008F9B4` | `8008F96C` | `8008FBE4` | `8008FC88` | TermPrim | PRIM_LIBGPU_3_3.OBJ:TermPrim | PSY-Q 3.3 |
| `8008F9CC` | `8008F984` | `8008FBFC` | `8008FCA0` | SetSemiTrans | PRIM_LIBGPU_2_6.OBJ:SetSemiTrans | PSY-Q 2.6 |
| `8008F9F4` | `8008F9AC` | `8008FC24` | `8008FCC8` | SetShadeTex | PRIM_LIBGPU_2_6.OBJ:SetShadeTex | PSY-Q 2.6 |
| `8008FA1C` | `8008F9D4` | `8008FC4C` | `8008FCF0` | SetPolyF3 | PRIM_LIBGPU_3_7.OBJ:SetPolyF3 | PSY-Q 3.7 |
| `8008FA30` | `8008F9E8` | `8008FC60` | `8008FD04` | SetPolyFT3 | PRIM_LIBGPU_3_7.OBJ:SetPolyFT3 | PSY-Q 3.7 |
| `8008FA44` | `8008F9FC` | `8008FC74` | `8008FD18` | SetPolyG3 | PRIM_LIBGPU_3_7.OBJ:SetPolyG3 | PSY-Q 3.7 |
| `8008FA58` | `8008FA10` | `8008FC88` | `8008FD2C` | SetPolyGT3 | PRIM_LIBGPU_3_7.OBJ:SetPolyGT3 | PSY-Q 3.7 |
| `8008FA6C` | `8008FA24` | `8008FC9C` | `8008FD40` | SetPolyF4 | PRIM_LIBGPU_3_7.OBJ:SetPolyF4 | PSY-Q 3.7 |
| `8008FA80` | `8008FA38` | `8008FCB0` | `8008FD54` | SetPolyFT4 | PRIM_LIBGPU_3_7.OBJ:SetPolyFT4 | PSY-Q 3.7 |
| `8008FA94` | `8008FA4C` | `8008FCC4` | `8008FD68` | SetPolyG4 | PRIM_LIBGPU_3_7.OBJ:SetPolyG4 | PSY-Q 3.7 |
| `8008FAA8` | `8008FA60` | `8008FCD8` | `8008FD7C` | SetPolyGT4 | PRIM_LIBGPU_3_7.OBJ:SetPolyGT4 | PSY-Q 3.7 |
| `8008FABC` | `8008FA74` | `8008FCEC` | `8008FD90` | SetSprt8 | PRIM_LIBGPU_3_7.OBJ:SetSprt8 | PSY-Q 3.7 |
| `8008FAD0` | `8008FA88` | `8008FD00` | `8008FDA4` | SetSprt16 | PRIM_LIBGPU_3_7.OBJ:SetSprt16 | PSY-Q 3.7 |
| `8008FAE4` | `8008FA9C` | `8008FD14` | `8008FDB8` | SetSprt | PRIM_LIBGPU_3_7.OBJ:SetSprt | PSY-Q 3.7 |
| `8008FAF8` | `8008FAB0` | `8008FD28` | `8008FDCC` | SetTile1 | PRIM_LIBGPU_3_7.OBJ:SetTile1 | PSY-Q 3.7 |
| `8008FB0C` | `8008FAC4` | `8008FD3C` | `8008FDE0` | SetTile8 | PRIM_LIBGPU_3_7.OBJ:SetTile8 | PSY-Q 3.7 |
| `8008FB20` | `8008FAD8` | `8008FD50` | `8008FDF4` | SetTile16 | PRIM_LIBGPU_3_7.OBJ:SetTile16 | PSY-Q 3.7 |
| `8008FB34` | `8008FAEC` | `8008FD64` | `8008FE08` | SetTile | PRIM_LIBGPU_3_7.OBJ:SetTile | PSY-Q 3.7 |
| `8008FB48` | `8008FB00` | `8008FD78` | `8008FE1C` | SetLineF2 | PRIM_LIBGPU_3_7.OBJ:SetLineF2 | PSY-Q 3.7 |
| `8008FB5C` | `8008FB14` | `8008FD8C` | `8008FE30` | SetLineG2 | PRIM_LIBGPU_3_7.OBJ:SetLineG2 | PSY-Q 3.7 |
| `8008FB70` | `8008FB28` | `8008FDA0` | `8008FE44` | SetLineF3 | P29.OBJ:SetLineF3 | stock(all versions identical) |
| `8008FB90` | `8008FB48` | `8008FDC0` | `8008FE64` | SetLineG3 | PRIM_LIBGPU_3_7.OBJ:SetLineG3 | PSY-Q 3.7 |
| `8008FBB0` | `8008FB68` | `8008FDE0` | `8008FE84` | SetLineF4 | P31.OBJ:SetLineF4 | stock(all versions identical) |
| `8008FBD0` | `8008FB88` | `8008FE00` | `8008FEA4` | SetLineG4 | PRIM_LIBGPU_3_7.OBJ:SetLineG4 | PSY-Q 3.7 |
| `8008FBF0` | `8008FBA8` | `8008FE20` | `8008FEC4` | SetDrawTPage | PRIM_LIBGPU_4_0.OBJ:SetDrawTPage | PSY-Q 4.0 |
| `8008FC1C` | `8008FBD4` | `8008FE4C` | `8008FEF0` | SetDrawMove | P34.OBJ:SetDrawMove | stock(all versions identical) |
| `8008FC7C` | `8008FC34` | `8008FEAC` | `8008FF50` | SetDrawLoad | PRIM_LIBGPU_3_7.OBJ:SetDrawLoad | PSY-Q 3.7 |
| `8008FCE8` | `8008FCA0` | `8008FF18` | `8008FFBC` | MargePrim | PRIM_LIBGPU_3_6.OBJ:MargePrim | PSY-Q 3.6 |
| `8008FD20` | `8008FCD8` | `8008FF50` | `8008FFF4` | DumpDrawEnv | PRIM_LIBGPU_4_0.OBJ:DumpDrawEnv | PSY-Q 4.0 |
| `8008FE34` | `8008FDEC` | `80090064` | `80090108` | DumpDispEnv | PRIM_LIBGPU_3_3.OBJ:DumpDispEnv | PSY-Q 3.3 |
| `8008FEE0` | `8008FE98` | `80090110` | `800901B4` | ResetGraph | SYS_LIBGPU_3_7.OBJ:ResetGraph | PSY-Q 3.7 |
| `80090064` | `8009001C` | `80090294` | `80090338` | SetGraphReverse | SYS_LIBGPU_3_7.OBJ:SetGraphReverse | PSY-Q 3.7 |
| `80090178` | `80090130` | `800903A8` | `8009044C` | SetGraphDebug | SYS_LIBGPU_3_7.OBJ:SetGraphDebug | PSY-Q 3.7 |
| `800901DC` | `80090194` | `8009040C` | `800904B0` | SetGraphQueue | SYS_LIBGPU_3_7.OBJ:SetGraphQueue | PSY-Q 3.7 |
| `80090288` | `80090240` | `800904B8` | `8009055C` | GetGraphType | SYS_LIBGPU_2_6.OBJ:GetGraphType | PSY-Q 2.6 |
| `80090298` | `80090250` | `800904C8` | `8009056C` | GetGraphDebug | SYS_LIBGPU_2_6.OBJ:GetGraphDebug | PSY-Q 2.6 |
| `800902A8` | `80090260` | `800904D8` | `8009057C` | DrawSyncCallback | SYS_LIBGPU_3_3.OBJ:DrawSyncCallback | PSY-Q 3.3 |
| `80090304` | `800902BC` | `80090534` | `800905D8` | SetDispMask | SYS_LIBGPU_3_7.OBJ:SetDispMask | PSY-Q 3.7 |
| `800903A0` | `80090358` | `800905D0` | `80090674` | DrawSync | SYS_LIBGPU_3_3.OBJ:DrawSync | PSY-Q 3.3 |
| `8009040C` | `800903C4` | `8009063C` | `800906E0` | checkRECT | SYS_LIBGPU_3_7.OBJ:checkRECT | PSY-Q 3.7 |
| `80090534` | `800904EC` | `80090764` | `80090808` | ClearImage | SYS_LIBGPU_3_7.OBJ:ClearImage | PSY-Q 3.7 |
| `800905C8` | `80090580` | `800907F8` | `8009089C` | ClearImage2 | SYS_LIBGPU_3_7.OBJ:ClearImage2 | PSY-Q 3.7 |
| `80090664` | `8009061C` | `80090894` | `80090938` | LoadImage | SYS_LIBGPU_3_7.OBJ:LoadImage | PSY-Q 3.7 |
| `800906C8` | `80090680` | `800908F8` | `8009099C` | StoreImage | SYS_LIBGPU_3_7.OBJ:StoreImage | PSY-Q 3.7 |
| `8009072C` | `800906E4` | `8009095C` | `80090A00` | MoveImage | SYS_LIBGPU_3_7.OBJ:MoveImage | PSY-Q 3.7 |
| `800907F0` | `800907A8` | `80090A20` | `80090AC4` | ClearOTag | SYS_LIBGPU_3_3.OBJ:ClearOTag | PSY-Q 3.3 |
| `800908A8` | `80090860` | `80090AD8` | `80090B7C` | ClearOTagR | SYS_LIBGPU_3_3.OBJ:ClearOTagR | PSY-Q 3.3 |
| `80090940` | `800908F8` | `80090B70` | `80090C14` | DrawPrim | SYS_LIBGPU_3_3.OBJ:DrawPrim | PSY-Q 3.3 |
| `800909A0` | `80090958` | `80090BD0` | `80090C74` | DrawOTag | SYS_LIBGPU_3_3.OBJ:DrawOTag | PSY-Q 3.3 |
| `80090A14` | `800909CC` | `80090C44` | `80090CE8` | PutDrawEnv | SYS_LIBGPU_3_7.OBJ:PutDrawEnv | PSY-Q 3.7 |
| `80090B18` | `80090AD0` | `80090D48` | `80090DEC` | DrawOTagEnv | SYS_LIBGPU_3_7.OBJ:DrawOTagEnv | PSY-Q 3.7 |
| `80090C34` | `80090BEC` | `80090E64` | `80090F08` | GetDrawEnv | SYS_LIBGPU_3_7.OBJ:GetDrawEnv | PSY-Q 3.7 |
| `80090C6C` | `80090C24` | `80090E9C` | `80090F40` | PutDispEnv | SYS_LIBGPU_3_7.OBJ:PutDispEnv | PSY-Q 3.7 |
| `80091114` | `800910CC` | `80091344` | `800913E8` | GetDispEnv | SYS_LIBGPU_3_7.OBJ:GetDispEnv | PSY-Q 3.7 |
| `8009114C` | `80091104` | `8009137C` | `80091420` | GetODE | SYS_LIBGPU_3_7.OBJ:GetODE | PSY-Q 3.7 |
| `8009117C` | `80091134` | `800913AC` | `80091450` | SetTexWindow | SYS_LIBGPU_3_7.OBJ:SetTexWindow | PSY-Q 3.7 |
| `800911B8` | `80091170` | `800913E8` | `8009148C` | SetDrawArea | SYS_LIBGPU_3_7.OBJ:SetDrawArea | PSY-Q 3.7 |
| `8009123C` | `800911F4` | `8009146C` | `80091510` | SetDrawOffset | SYS_LIBGPU_3_7.OBJ:SetDrawOffset | PSY-Q 3.7 |

### SDK `80091280` to `80095900` (disc 1 en-us)

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80091280` | `80091238` | `800914B0` | `80091554` | SetPriority | SYS_LIBGPU_3_7.OBJ:SetPriority | PSY-Q 3.7 |
| `800912AC` | `80091264` | `800914DC` | `80091580` | SetDrawMode | SYS_LIBGPU_3_7.OBJ:SetDrawMode | PSY-Q 3.7 |
| `80091304` | `800912BC` | `80091534` | `800915D8` | SetDrawEnv | SYS_LIBGPU_3_7.OBJ:SetDrawEnv | PSY-Q 3.7 |
| `8009151C` | `800914D4` | `8009174C` | `800917F0` | SetDrawEnv2 | SYS_LIBGPU_3_7.OBJ:SetDrawEnv2 | PSY-Q 3.7 |
| `800917AC` | `80091764` | `800919DC` | `80091A80` | get_mode | SYS_LIBGPU_3_7.OBJ:get_mode | PSY-Q 3.7 |
| `80091804` | `800917BC` | `80091A34` | `80091AD8` | get_cs | SYS_LIBGPU_3_7.OBJ:get_cs | PSY-Q 3.7 |
| `800918D0` | `80091888` | `80091B00` | `80091BA4` | get_ce | SYS_LIBGPU_3_7.OBJ:get_ce | PSY-Q 3.7 |
| `8009199C` | `80091954` | `80091BCC` | `80091C70` | get_ofs | SYS_LIBGPU_3_7.OBJ:get_ofs | PSY-Q 3.7 |
| `800919E0` | `80091998` | `80091C10` | `80091CB4` | get_tw | GPUSYS.OBJ:get_tw | stock(all versions identical) |
| `80091A64` | `80091A1C` | `80091C94` | `80091D38` | get_dx | SYS_LIBGPU_3_7.OBJ:get_dx | PSY-Q 3.7 |
| `80091B14` | `80091ACC` | `80091D44` | `80091DE8` | GPU_clearque | GPUSYS.OBJ:GPU_clearque | stock(all versions identical) |
| `80091B2C` | `80091AE4` | `80091D5C` | `80091E00` | _otc | SYS_LIBGPU_3_3.OBJ:_otc | PSY-Q 3.3 |
| `80091C14` | `80091BCC` | `80091E44` | `80091EE8` | _clr | SYS_LIBGPU_3_7.OBJ:_clr | PSY-Q 3.7 |
| `80091E70` | `80091E28` | `800920A0` | `80092144` | _dws | SYS_LIBGPU_3_7.OBJ:_dws | PSY-Q 3.7 |
| `800920AC` | `80092064` | `800922DC` | `80092380` | _drs | SYS_LIBGPU_3_7.OBJ:_drs | PSY-Q 3.7 |
| `80092330` | `800922E8` | `80092560` | `80092604` | _ctl | SYS_LIBGPU_3_5.OBJ:_ctl | PSY-Q 3.5 |
| `80092358` | `80092310` | `80092588` | `8009262C` | _getctl | SYS_LIBGPU_3_5.OBJ:_getctl | PSY-Q 3.5 |
| `8009236C` | `80092324` | `8009259C` | `80092640` | _cwb | SYS_LIBGPU_3_3.OBJ:_cwb | PSY-Q 3.3 |
| `800923BC` | `80092374` | `800925EC` | `80092690` | _cwc | SYS_LIBGPU_3_3.OBJ:_cwc | PSY-Q 3.3 |
| `80092408` | `800923C0` | `80092638` | `800926DC` | _param | SYS_LIBGPU_3_3.OBJ:_param | PSY-Q 3.3 |
| `80092438` | `800923F0` | `80092668` | `8009270C` | siocons | SIOHANDL_LIBSIO_3_6.OBJ:siocons | PSY-Q 3.6 |
| `8009245C` | `80092414` | `8009268C` | `80092730` | _addque2 | SYS_LIBGPU_3_7.OBJ:_addque2 | PSY-Q 3.7 |
| `8009273C` | `800926F4` | `8009296C` | `80092A10` | _exeque | SYS_LIBGPU_3_7.OBJ:_exeque | PSY-Q 3.7 |
| `80092A28` | `800929E0` | `80092C58` | `80092CFC` | _reset | SYS_LIBGPU_3_7.OBJ:_reset | PSY-Q 3.7 |
| `80092B84` | `80092B3C` | `80092DB4` | `80092E58` | _sync | SYS_LIBGPU_3_7.OBJ:_sync | PSY-Q 3.7 |
| `80092CCC` | `80092C84` | `80092EFC` | `80092FA0` | set_alarm | SYS_LIBGPU_3_3.OBJ:set_alarm | PSY-Q 3.3 |
| `80092D00` | `80092CB8` | `80092F30` | `80092FD4` | (+0x19fc within SetDrawEnv) | UNRESOLVED | - |
| `80092E5C` | `80092E14` | `8009308C` | `80093130` | CD_set_test_parmnum | BIOS_LIBCD_2_6.OBJ:CD_set_test_parmnum | PSY-Q 2.6 |
| `80092E6C` | `80092E24` | `8009309C` | `80093140` | _version | SYS_LIBGPU_3_7.OBJ:_version | PSY-Q 3.7 |
| `80092F48` | `80092F00` | `80093178` | `8009321C` | memset | GPUSYS.OBJ:memset | stock(all versions identical) |
| `80092F74` | `80092F2C` | `800931A4` | `80093248` | OpenTIM | T00.OBJ:OpenTIM | stock(all versions identical) |
| `80092F84` | `80092F3C` | `800931B4` | `80093258` | ReadTIM | TMD_LIBGPU_3_7.OBJ:ReadTIM | PSY-Q 3.7 |
| `80092FEC` | `80092FA4` | `8009321C` | `800932C0` | OpenTMD | T01.OBJ:OpenTMD | stock(all versions identical) |
| `8009302C` | `80092FE4` | `8009325C` | `80093300` | ReadTMD | TMD_LIBGPU_3_7.OBJ:ReadTMD | PSY-Q 3.7 |
| `800932D8` | `80093290` | `80093508` | `800935AC` | get_tim_addr | TMD_LIBGPU_3_7.OBJ:get_tim_addr | PSY-Q 3.7 |
| `800933F8` | `800933B0` | `80093628` | `800936CC` | get_tmd_addr | TMD_LIBGPU_3_7.OBJ:get_tmd_addr | PSY-Q 3.7 |
| `80093590` | `80093548` | `800937C0` | `80093864` | unpack_packet | TMD_LIBGPU_4_0.OBJ:unpack_packet | PSY-Q 4.0 |
| `80094870` | `80094828` | `80094AA0` | `80094B44` | DecDCTReset | LIBPRESS_LIBPRESS_3_3.OBJ:DecDCTReset | PSY-Q 3.3 |
| `800948A8` | `80094860` | `80094AD8` | `80094B7C` | DecDCTGetEnv | LIBPRESS_LIBPRESS_3_7.OBJ:DecDCTGetEnv | PSY-Q 3.7 |
| `80094934` | `800948EC` | `80094B64` | `80094C08` | DecDCTPutEnv | LIBPRESS_LIBPRESS_3_7.OBJ:DecDCTPutEnv | PSY-Q 3.7 |
| `800949D0` | `80094988` | `80094C00` | `80094CA4` | DecDCTBufSize | LIBPRESS_LIBPRESS_2_6.OBJ:DecDCTBufSize | PSY-Q 2.6 |
| `800949DC` | `80094994` | `80094C0C` | `80094CB0` | DecDCTin | LIBPRESS_LIBPRESS_3_3.OBJ:DecDCTin | PSY-Q 3.3 |
| `80094A58` | `80094A10` | `80094C88` | `80094D2C` | DecDCTout | LIBPRESS_LIBPRESS_3_3.OBJ:DecDCTout | PSY-Q 3.3 |
| `80094A78` | `80094A30` | `80094CA8` | `80094D4C` | DecDCTinSync | LIBPRESS_LIBPRESS_3_6.OBJ:DecDCTinSync | PSY-Q 3.6 |
| `80094AB4` | `80094A6C` | `80094CE4` | `80094D88` | DecDCToutSync | LIBPRESS_LIBPRESS_3_6.OBJ:DecDCToutSync | PSY-Q 3.6 |
| `80094AF0` | `80094AA8` | `80094D20` | `80094DC4` | DecDCTinCallback | LIBPRESS_LIBPRESS_3_3.OBJ:DecDCTinCallback | PSY-Q 3.3 |
| `80094B14` | `80094ACC` | `80094D44` | `80094DE8` | DecDCToutCallback | LIBPRESS_LIBPRESS_3_7.OBJ:DecDCToutCallback | PSY-Q 3.7 |
| `80094B38` | `80094AF0` | `80094D68` | `80094E0C` | MDEC_reset | LIBPRESS_LIBPRESS_3_7.OBJ:MDEC_reset | PSY-Q 3.7 |
| `80094C34` | `80094BEC` | `80094E64` | `80094F08` | MDEC_in | LIBPRESS_LIBPRESS_3_3.OBJ:MDEC_in | PSY-Q 3.3 |
| `80094CC8` | `80094C80` | `80094EF8` | `80094F9C` | MDEC_out | LIBPRESS_LIBPRESS_3_3.OBJ:MDEC_out | PSY-Q 3.3 |
| `80094D58` | `80094D10` | `80094F88` | `8009502C` | MDEC_in_sync | LIBPRESS_LIBPRESS_3_4.OBJ:MDEC_in_sync | PSY-Q 3.4 |
| `80094DF0` | `80094DA8` | `80095020` | `800950C4` | MDEC_in_sync | LIBPRESS_LIBPRESS_3_3.OBJ:MDEC_in_sync | PSY-Q 3.3 |
| `80094E88` | `80094E40` | `800950B8` | `8009515C` | GPU_clearque | GPUSYS.OBJ:GPU_clearque | stock(all versions identical) |
| `80094EA0` | `80094E58` | `800950D0` | `80095174` | timeout | LIBPRESS_LIBPRESS_3_5.OBJ:timeout | PSY-Q 3.5 |
| `80094FD0` | `80094F88` | `80095200` | `800952A4` | (+0x4bc within DecDCToutCallback) | VLC_C_LIBPRESS_3_7.OBJ | PSY-Q 3.7 |
| `80094FD4` | `80094F8C` | `80095204` | `800952A8` | DecDCTvlcSize | VLC_LIBPRESS_3_5.OBJ:DecDCTvlcSize | PSY-Q 3.5 |
| `80095004` | `80094FBC` | `80095234` | `800952D8` | DecDCTvlc | VLC_LIBPRESS_3_6.OBJ:DecDCTvlc | PSY-Q 3.6 |
| `80095368` | `80095320` | `80095598` | `8009563C` | _bu_init | C112_LIBAPI_2_6.OBJ:_bu_init | PSY-Q 2.6 |
| `80095378` | `80095330` | `800955A8` | `8009564C` | InitCARD | INIT_LIBCARD_3_6.OBJ:InitCARD | PSY-Q 3.6 |
| `800953CC` | `80095384` | `800955FC` | `800956A0` | StartCARD | INIT_LIBCARD_3_6.OBJ:StartCARD | PSY-Q 3.6 |
| `80095404` | `800953BC` | `80095634` | `800956D8` | StopCARD | INIT_LIBCARD_3_6.OBJ:StopCARD | PSY-Q 3.6 |
| `80095434` | `800953EC` | `80095664` | `80095708` | InitCARD2 | A74_LIBCARD_3_6.OBJ:InitCARD2 | PSY-Q 3.6 |
| `80095444` | `800953FC` | `80095674` | `80095718` | StartCARD2 | A75_LIBCARD_3_6.OBJ:StartCARD2 | PSY-Q 3.6 |
| `80095454` | `8009540C` | `80095684` | `80095728` | StopCARD2 | A76_LIBCARD_3_6.OBJ:StopCARD2 | PSY-Q 3.6 |
| `80095464` | `8009541C` | `80095694` | `80095738` | _ExitCard | END_LIBCARD_3_6.OBJ:_ExitCard | PSY-Q 3.6 |
| `800954E4` | `8009549C` | `80095714` | `800957B8` | (+0x80 within _ExitCard) | PATCH_LIBCARD_3_6.OBJ | PSY-Q 3.6 |
| `8009553C` | `800954F4` | `8009576C` | `80095810` | _patch_card | PATCH_LIBCARD_3_6.OBJ:_patch_card | PSY-Q 3.6 |
| `800955F4` | `800955AC` | `80095824` | `800958C8` | _patch_card2 | PATCH_LIBCARD_3_6.OBJ:_patch_card2 | PSY-Q 3.6 |
| `80095684` | `8009563C` | `800958B4` | `80095958` | InitHeap | C57_LIBAPI_2_6.OBJ:InitHeap | PSY-Q 2.6 |
| `80095694` | `8009564C` | `800958C4` | `80095968` | FlushCache | C68_LIBAPI_2_6.OBJ:FlushCache | PSY-Q 2.6 |
| `800956A4` | `8009565C` | `800958D4` | `80095978` | GPU_cw | C73_LIBAPI_2_6.OBJ:GPU_cw | PSY-Q 2.6 |
| `800956B4` | `8009566C` | `800958E4` | `80095988` | (+0x10 within GPU_cw) | C114_LIBAPI_4_2.OBJ | PSY-Q 4.2 |
| `800956BC` | `80095674` | `800958EC` | `80095990` | _96_remove | C114_LIBAPI_3_6.OBJ:_96_remove | PSY-Q 3.6 |
| `800956D4` | `8009568C` | `80095904` | `800959A8` | DeliverEvent | A07_LIBAPI_2_6.OBJ:DeliverEvent | PSY-Q 2.6 |
| `800956E4` | `8009569C` | `80095914` | `800959B8` | OpenEvent | A08_LIBAPI_2_6.OBJ:OpenEvent | PSY-Q 2.6 |
| `800956F4` | `800956AC` | `80095924` | `800959C8` | CloseEvent | A09_LIBAPI_2_6.OBJ:CloseEvent | PSY-Q 2.6 |
| `80095704` | `800956BC` | `80095934` | `800959D8` | WaitEvent | A10_LIBAPI_2_6.OBJ:WaitEvent | PSY-Q 2.6 |
| `80095714` | `800956CC` | `80095944` | `800959E8` | TestEvent | A11_LIBAPI_2_6.OBJ:TestEvent | PSY-Q 2.6 |
| `80095724` | `800956DC` | `80095954` | `800959F8` | EnableEvent | A12_LIBAPI_2_6.OBJ:EnableEvent | PSY-Q 2.6 |
| `80095734` | `800956EC` | `80095964` | `80095A08` | DisableEvent | A13_LIBAPI_2_6.OBJ:DisableEvent | PSY-Q 2.6 |
| `80095744` | `800956FC` | `80095974` | `80095A18` | OpenTh | A14_LIBAPI_2_6.OBJ:OpenTh | PSY-Q 2.6 |
| `80095754` | `8009570C` | `80095984` | `80095A28` | CloseTh | A15_LIBAPI_2_6.OBJ:CloseTh | PSY-Q 2.6 |
| `80095764` | `8009571C` | `80095994` | `80095A38` | ChangeTh | A16_LIBAPI_2_6.OBJ:ChangeTh | PSY-Q 2.6 |
| `80095774` | `8009572C` | `800959A4` | `80095A48` | ReturnFromException | A23_LIBAPI_2_6.OBJ:ReturnFromException | PSY-Q 2.6 |
| `80095784` | `8009573C` | `800959B4` | `80095A58` | ResetEntryInt | A24_LIBAPI_2_6.OBJ:ResetEntryInt | PSY-Q 2.6 |
| `80095794` | `8009574C` | `800959C4` | `80095A68` | HookEntryInt | A25_LIBAPI_2_6.OBJ:HookEntryInt | PSY-Q 2.6 |
| `800957A4` | `8009575C` | `800959D4` | `80095A78` | EnterCriticalSection | A36_LIBAPI_2_6.OBJ:EnterCriticalSection | PSY-Q 2.6 |
| `800957B4` | `8009576C` | `800959E4` | `80095A88` | ExitCriticalSection | A37_LIBAPI_2_6.OBJ:ExitCriticalSection | PSY-Q 2.6 |
| `800957C4` | `8009577C` | `800959F4` | `80095A98` | open | A50_LIBAPI_2_6.OBJ:open | PSY-Q 2.6 |
| `800957D4` | `8009578C` | `80095A04` | `80095AA8` | lseek | A51_LIBAPI_2_6.OBJ:lseek | PSY-Q 2.6 |
| `800957E4` | `8009579C` | `80095A14` | `80095AB8` | read | A52_LIBAPI_2_6.OBJ:read | PSY-Q 2.6 |
| `800957F4` | `800957AC` | `80095A24` | `80095AC8` | write | A53_LIBAPI_2_6.OBJ:write | PSY-Q 2.6 |
| `80095804` | `800957BC` | `80095A34` | `80095AD8` | close | A54_LIBAPI_2_6.OBJ:close | PSY-Q 2.6 |
| `80095814` | `800957CC` | `80095A44` | `80095AE8` | format | A65_LIBAPI_2_6.OBJ:format | PSY-Q 2.6 |
| `80095824` | `800957DC` | `80095A54` | `80095AF8` | nextfile | A67_LIBAPI_2_6.OBJ:nextfile | PSY-Q 2.6 |
| `80095834` | `800957EC` | `80095A64` | `80095B08` | ChangeClearPAD | A91_LIBAPI_2_6.OBJ:ChangeClearPAD | PSY-Q 2.6 |
| `80095844` | `800957FC` | `80095A74` | `80095B18` | GetGp | A94_LIBAPI_3_0.OBJ:GetGp | PSY-Q 3.0 |
| `80095854` | `8009580C` | `80095A84` | `80095B28` | ChangeClearRCnt | L10_LIBAPI_2_6.OBJ:ChangeClearRCnt | PSY-Q 2.6 |
| `80095864` | `8009581C` | `80095A94` | `80095B38` | SetRCnt | COUNTER_LIBAPI_3_7.OBJ:SetRCnt | PSY-Q 3.7 |
| `80095900` | `800958B8` | `80095B30` | `80095BD4` | GetRCnt | COUNTER_LIBAPI_3_0.OBJ:GetRCnt | PSY-Q 3.0 |

### SDK `80095938` to `80098894` (disc 1 en-us)

| Disc 1 en-us | Disc 2 en-us | Disc 1 ja-jp | Disc 2 ja-jp | Name | Source | Version |
|---|---|---|---|---|---|---|
| `80095938` | `800958F0` | `80095B68` | `80095C0C` | StartRCnt | COUNTER_LIBAPI_4_1.OBJ:StartRCnt | PSY-Q 4.1 |
| `80095968` | `80095920` | `80095B98` | `80095C3C` | StopRCnt | COUNTER_LIBAPI_4_1.OBJ:StopRCnt | PSY-Q 4.1 |
| `8009599C` | `80095954` | `80095BCC` | `80095C70` | ResetRCnt | COUNTER_LIBAPI_3_3.OBJ:ResetRCnt | PSY-Q 3.3 |
| `800959D4` | `8009598C` | `80095C04` | `80095CA8` | firstfile | FIRST.OBJ:firstfile | stock(all versions identical) |
| `80095C74` | `80095C2C` | `80095EA4` | `80095F48` | firstfile2 | A66_LIBAPI_4_2.OBJ:firstfile2 | PSY-Q 4.2 |
| `80095C84` | `80095C3C` | `80095EB4` | `80095F58` | PadChkVsync | PADENTRY_LIBPAD_4_2.OBJ:PadChkVsync | PSY-Q 4.2 |
| `80095CA4` | `80095C5C` | `80095ED4` | `80095F78` | PadStartCom | PADENTRY_LIBPAD_4_2.OBJ:PadStartCom | PSY-Q 4.2 |
| `80095CC4` | `80095C7C` | `80095EF4` | `80095F98` | PadStopCom | PADENTRY_LIBPAD_4_2.OBJ:PadStopCom | PSY-Q 4.2 |
| `80095CE4` | `80095C9C` | `80095F14` | `80095FB8` | PadChkMtap | PADENTRY_LIBPAD_4_2.OBJ:PadChkMtap | PSY-Q 4.2 |
| `80095D30` | `80095CE8` | `80095F60` | `80096004` | PadGetState | PADENTRY_LIBPAD_4_2.OBJ:PadGetState | PSY-Q 4.2 |
| `80095DF0` | `80095DA8` | `80096020` | `800960C4` | PadInfoMode | PADENTRY_LIBPAD_4_2.OBJ:PadInfoMode | PSY-Q 4.2 |
| `80095EE8` | `80095EA0` | `80096118` | `800961BC` | PadInfoAct | PADENTRY_LIBPAD_4_2.OBJ:PadInfoAct | PSY-Q 4.2 |
| `80095FBC` | `80095F74` | `800961EC` | `80096290` | PadInfoComb | PADENTRY_LIBPAD_4_2.OBJ:PadInfoComb | PSY-Q 4.2 |
| `80096064` | `8009601C` | `80096294` | `80096338` | PadSetActAlign | PADENTRY_LIBPAD_4_2.OBJ:PadSetActAlign | PSY-Q 4.2 |
| `8009609C` | `80096054` | `800962CC` | `80096370` | PadSetMainMode | PADENTRY_LIBPAD_4_2.OBJ:PadSetMainMode | PSY-Q 4.2 |
| `800960E4` | `8009609C` | `80096314` | `800963B8` | PadSetAct | PADENTRY_LIBPAD_4_2.OBJ:PadSetAct | PSY-Q 4.2 |
| `80096134` | `800960EC` | `80096364` | `80096408` | PadEnableCom | PADMAIN_LIBPAD_4_2.OBJ:PadEnableCom | PSY-Q 4.2 |
| `8009624C` | `80096204` | `8009647C` | `80096520` | _padSetVsyncParam | PADMAIN_LIBPAD_4_2.OBJ:_padSetVsyncParam | PSY-Q 4.2 |
| `8009644C` | `80096404` | `8009667C` | `80096720` | _padChkVsync | PADMAIN_LIBPAD_4_2.OBJ:_padChkVsync | PSY-Q 4.2 |
| `80096460` | `80096418` | `80096690` | `80096734` | _padStartCom | PADMAIN_LIBPAD_4_2.OBJ:_padStartCom | PSY-Q 4.2 |
| `8009652C` | `800964E4` | `8009675C` | `80096800` | _padStopCom | PADMAIN_LIBPAD_4_2.OBJ:_padStopCom | PSY-Q 4.2 |
| `80096570` | `80096528` | `800967A0` | `80096844` | _padInitSioMode | PADMAIN_LIBPAD_4_2.OBJ:_padInitSioMode | PSY-Q 4.2 |
| `8009684C` | `80096804` | `80096A7C` | `80096B20` | _padSioRW | PADMAIN_LIBPAD_4_3.OBJ:_padSioRW | PSY-Q 4.3 |
| `80096A24` | `800969DC` | `80096C54` | `80096CF8` | _padSioRW2 | LIBPAD.LIB:PADMAIN:_padSioRW2 | custom-built (tools/custom-sdk) |
| `80096C58` | `80096C10` | `80096E88` | `80096F2C` | _padClrIntSio0 | PADMAIN_LIBPAD_4_2.OBJ:_padClrIntSio0 | PSY-Q 4.2 |
| `80096CE8` | `80096CA0` | `80096F18` | `80096FBC` | _padWaitRXready | LIBPAD.LIB:PADMAIN:_padWaitRXready | custom-built (tools/custom-sdk) |
| `80096D14` | `80096CCC` | `80096F44` | `80096FE8` | SysEnqIntRP | L02_COMB_2_6.OBJ:SysEnqIntRP | PSY-Q 2.6 |
| `80096D24` | `80096CDC` | `80096F54` | `80096FF8` | SysDeqIntRP | L03_LIBAPI_2_6.OBJ:SysDeqIntRP | PSY-Q 2.6 |
| `80096D34` | `80096CEC` | `80096F64` | `80097008` | _padSetAct | PADCMD_LIBPAD_4_2.OBJ:_padSetAct | PSY-Q 4.2 |
| `80096D40` | `80096CF8` | `80096F70` | `80097014` | _padSetCmd | PADCMD_LIBPAD_4_2.OBJ:_padSetCmd | PSY-Q 4.2 |
| `80096D50` | `80096D08` | `80096F80` | `80097024` | _padSendAtLoadInfo | PADCMD_LIBPAD_4_2.OBJ:_padSendAtLoadInfo | PSY-Q 4.2 |
| `80096DD4` | `80096D8C` | `80097004` | `800970A8` | _padRecvAtLoadInfo | PADCMD_LIBPAD_4_2.OBJ:_padRecvAtLoadInfo | PSY-Q 4.2 |
| `80096F20` | `80096ED8` | `80097150` | `800971F4` | _padGetActSize | PADCMD_LIBPAD_4_2.OBJ:_padGetActSize | PSY-Q 4.2 |
| `80096F58` | `80096F10` | `80097188` | `8009722C` | _padLoadActInfo | PADCMD_LIBPAD_4_2.OBJ:_padLoadActInfo | PSY-Q 4.2 |
| `80097348` | `80097300` | `80097578` | `8009761C` | _padSetActAlign | PADCMD_LIBPAD_4_2.OBJ:_padSetActAlign | PSY-Q 4.2 |
| `80097494` | `8009744C` | `800976C4` | `80097768` | _padSetMainMode | PADCMD_LIBPAD_4_2.OBJ:_padSetMainMode | PSY-Q 4.2 |
| `800975E0` | `80097598` | `80097810` | `800978B4` | _padCmdParaMode | PADCMD_LIBPAD_4_2.OBJ:_padCmdParaMode | PSY-Q 4.2 |
| `80097694` | `8009764C` | `800978C4` | `80097968` | (+0xb4 within _padCmdParaMode) | LIBPAD.LIB:PADIF | custom-built (tools/custom-sdk) |
| `80097C74` | `80097C2C` | `80097EA4` | `80097F48` | PadInitDirect | PADPORTD_LIBPAD_4_2.OBJ:PadInitDirect | PSY-Q 4.2 |
| `800982D4` | `8009828C` | `80098504` | `800985A8` | _padInitDirSeq | PADSEQD_LIBPAD_4_2.OBJ:_padInitDirSeq | PSY-Q 4.2 |
| `80098640` | `800985F8` | `80098870` | `80098914` | _dirFailAuto | PADSEQD_LIBPAD_4_2.OBJ:_dirFailAuto | PSY-Q 4.2 |
| `80098754` | `8009870C` | `80098984` | `80098A28` | setRC2wait | WAITRC2_LIBPAD_4_3.OBJ:setRC2wait | PSY-Q 4.3 |
| `80098774` | `8009872C` | `800989A4` | `80098A48` | chkRC2wait | WAITRC2_LIBPAD_4_3.OBJ:chkRC2wait | PSY-Q 4.3 |
| `80098814` | `800987CC` | `80098A44` | `80098AE8` | (+0xa0 within chkRC2wait) | A63_LIBC_4_0.OBJ | PSY-Q 4.0 |
| `8009881C` | `800987D4` | `80098A4C` | `80098AF0` | puts | A63_LIBC_3_6.OBJ:puts | PSY-Q 3.6 |
| `80098834` | `800987EC` | `80098A64` | `80098B08` | setjmp | C19_LIBAPI_2_6.OBJ:setjmp | PSY-Q 2.6 |
| `80098844` | `800987FC` | `80098A74` | `80098B18` | strcmp | C23_LIBAPI_2_6.OBJ:strcmp | PSY-Q 2.6 |
| `80098854` | `8009880C` | `80098A84` | `80098B28` | strcpy | C25_LIBAPI_2_6.OBJ:strcpy | PSY-Q 2.6 |
| `80098864` | `8009881C` | `80098A94` | `80098B38` | bzero | C40_LIBAPI_2_6.OBJ:bzero | PSY-Q 2.6 |
| `80098874` | `8009882C` | `80098AA4` | `80098B48` | memcpy | C42_LIBAPI_2_6.OBJ:memcpy | PSY-Q 2.6 |
| `80098884` | `8009883C` | `80098AB4` | `80098B58` | memset | C43_LIBAPI_2_6.OBJ:memset | PSY-Q 2.6 |
| `80098894` | `8009884C` | `80098AC4` | `80098B68` | (unlabeled tail, within memset) | UNRESOLVED | - |
