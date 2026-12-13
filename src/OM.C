/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\OM.C
 */

#define SCA_TU_GROUND_ALT_DECL  // SCA.H: Sca_get_ground declared LONG NAME()

#include "EM\EM_BE.H"
#include "PL\PL_BE.H"
#include "TYPES.H"
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSN.H>
#include <LIBSND.H>
#include "OM.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "MIZU_SYS.H"
#include "OMA.H"
#include "ROOM.H"
#include "SCA.H"
#include "SUB.H"
#include "MATRIX.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_STOP.H"
#include "SCE\SCE_OM.H"

CC_WORK Cc_work;                  // colour/texture animation parts

SHORT Om_fall_old_dir_x;          // box Cdir_x when the fall direction was set; write-only
SHORT Om_fall_old_dir_y;          // unused
SHORT Om_fall_old_dir_z;          // box Cdir_z when the fall direction was set; write-only

SHORT Om_fall_dir_x;              // box fall direction on X: -1, 0 or +1
SHORT Om_fall_dir_y;              // unused
SHORT Om_fall_dir_z;              // box fall direction on Z: -1, 0 or +1

SHORT Om_fall_dir;                // unused

VOID Om_init(ULONG Om_no, ULONG* pTmd_adr)
{
    OBJ_MODEL_WORK* pOm; // slot being initialised
    MODEL_WORK* pMw;     // pOm viewed from its Attribute field, for the packet presets

    pOm = &G.Ob_model[Om_no];
    if (G.pOld_tmd != pTmd_adr)
    {
        G.pOld_tmd = pTmd_adr;
        Mapping_tmd(1, pTmd_adr, (ULONG)pOm->Tpage, (ULONG)pOm->Clut);
    }
    pMw = (MODEL_WORK*)&pOm->Attribute;
    pOm->pTmd = pTmd_adr + 3;
    *(LONG*)&pOm->Routine_0 = OM_FALL_IDLE;
    pOm->pTmd2 = pTmd_adr + 10;
    pOm->Poly_rgb = 0x808080;
    G.pFree_work = (UCHAR*)PresetObjectGT3_neo(pMw, (ULONG*)G.pFree_work, 0);
    G.pFree_work = (UCHAR*)PresetObjectGT4_neo(pMw, (ULONG*)G.pFree_work, 0);
}

VOID Col_chg_init(ULONG Col_wk_no, CC_PARTS_WORK* pCcp)
{
    ULONG Poly_num;      // polygon count of the TMD block
    ULONG Clut;          // CLUT id of the colour row
    ULONG i;
    ULONG D0;            // original packet CLUT y, GT4 over GT3; unset when the model has no polygons
    ULONG* p;            // current packet
    ULONG* pPkt;         // first packet of the block
    OBJ_MODEL_WORK* pMw; // model of the part
    RECT* pRect;         // source rect being set up

    pMw = pCcp->pOm;

    Clut = GetClut(0x130, Col_wk_no + 0x1E0);

    // GT3 packets, two per polygon (double buffered); the CLUT is the upper half of word 3
    Poly_num = ((TMD_MEM*)pMw->pTmd)->n_poly;
    pPkt = pMw->pPacket;
    p = pPkt;
    if (Poly_num)
    {
        D0 = pPkt[3] >> 22;
    }
    for (i = 0; i < Poly_num * 2; i++)
    {
        p[3] = (p[3] & 0xFFFF) | (Clut << 16);
        p += sizeof(POLY_GT3) / sizeof(ULONG);
    }

    // GT4 packets
    Poly_num = ((TMD_MEM*)pMw->pTmd2)->n_poly;
    pPkt = pMw->pPacket2;
    p = pPkt;
    if (Poly_num)
    {
        D0 = pPkt[3] >> 22;
    }
    for (i = 0; i < Poly_num * 2; i++)
    {
        p[3] = (p[3] & 0xFFFF) | (Clut << 16);
        p += sizeof(POLY_GT4) / sizeof(ULONG);
    }

    for (i = 0; i < 2; i++)
    {
        pRect = &pCcp->Cc_dr_rect[i];
        pRect->y = (SHORT)D0;
        pRect->w = 0x10;
        pRect->h = 1;
    }
}

VOID Tex_chg_init(ULONG Col_wk_no, CC_PARTS_WORK* pCcp)
{
    ULONG i;
    OBJ_MODEL_WORK* pMw;  // model of the part
    CC_PARTS_WORK* pPart; // Cc_work.Cc_parts entry for Col_wk_no
    RECT* pRect;          // source rect being set up

    pMw = pCcp->pOm;
    if (Cc_work.Ctex_old == pMw->Tpage)
    {
        return;
    }

    pPart = &Cc_work.Cc_parts[Col_wk_no];
    Cc_work.Ctex_old = pMw->Tpage;
    pPart->Cc_num++;
    pPart->Cc_cnt = pPart->Cc_wait;
    pPart->Cc_pos_x = (USHORT)((pMw->Tpage & 0xF) << 6);
    pPart->Cc_pos_y = (USHORT)((pMw->Tpage >> 4) << 8);
    for (i = 0; i < 2; i++)
    {
        pRect = &pPart->Cc_dr_rect[i];
        pRect->w = 0x20;
        pRect->h = 0x40;
    }
}

VOID Tex_ctr(VOID)
{
    CC_PARTS_WORK* pCcp; // current part
    DR_MOVE* pMove;      // copy packet of the current buffer
    RECT* pRect;         // source rect of the current buffer
    ULONG (*pOt)[16];    // ordering table of the current buffer
    ULONG i;             // part index
    ULONG D0;            // current draw buffer (G.Cbuf_id)
    ULONG D1;            // number of parts
    ULONG x;             // copy destination x
    ULONG y;             // copy destination y
    UCHAR Ctr;           // Cc_ctr of the part

    D1 = Cc_work.Ccol_no;
    if (D1 == 0)
    {
        return;
    }

    D0 = G.Cbuf_id;
    pCcp = Cc_work.Cc_parts;
    pOt = G.Ot2 + D0;
    i = 0;
    do
    {
        pMove = &pCcp->Cc_dr_move[D0];
        pRect = &pCcp->Cc_dr_rect[D0];
        Ctr = pCcp->Cc_ctr;
        if ((Ctr & COL_CHG) != 0)
        {
            Col_chg(pCcp, pRect, Ctr & 0x7F);
            x = 0x130;
            y = i + 0x1E0;
            SetDrawMove(pMove, pRect, x, y);
        }
        else if ((Ctr & 0x40) != 0)
        {
            Tex_chg(pCcp, pRect, Ctr & 0xBF);
            x = pCcp->Cc_pos_x;
            y = pCcp->Cc_pos_y;
            SetDrawMove(pMove, pRect, x, y);
        }
        AddPrim(pOt, pMove);
        pCcp++;
    } while (++i < D1);
}

VOID Col_chg(CC_PARTS_WORK* pCcp, RECT* pRect, ULONG Ctr)
{
    switch (Ctr)
    {
    case 0:
        pRect->x = (SHORT)(pCcp->Cc_num << 4);
        break;
    case 1:
        pRect->x = (SHORT)((pCcp->Cc_cnt / pCcp->Cc_wait) << 4);
        if ((ULONG)pCcp->Cc_cnt != (ULONG)pCcp->Cc_num * pCcp->Cc_wait - 1)
        {
            pCcp->Cc_cnt++;
        }
        break;
    case TC_LOOP:
        pRect->x = (SHORT)((pCcp->Cc_cnt / pCcp->Cc_wait) << 4);
        pCcp->Cc_cnt++;
        if ((ULONG)pCcp->Cc_cnt == (ULONG)pCcp->Cc_num * pCcp->Cc_wait)
        {
            pCcp->Cc_cnt = 0;
        }
        break;
    case 3:
        pRect->x = (SHORT)((pCcp->Cc_cnt / pCcp->Cc_wait) << 4);
        pCcp->Cc_cnt++;
        if ((ULONG)pCcp->Cc_cnt == (ULONG)pCcp->Cc_num * pCcp->Cc_wait)
        {
            pCcp->Cc_cnt -= pCcp->Cc_wait;
            pCcp->Cc_ctr = (COL_CHG | 4);
        }
        break;
    case 4:
        pCcp->Cc_cnt--;
        pRect->x = (SHORT)((pCcp->Cc_cnt / pCcp->Cc_wait) << 4);
        if (pCcp->Cc_cnt == 0)
        {
            pCcp->Cc_cnt += pCcp->Cc_wait;
            pCcp->Cc_ctr = (COL_CHG | 3);
        }
        break;
    }
}

VOID Tex_chg(CC_PARTS_WORK* pCcp, RECT* pRect, ULONG Ctr)
{
    switch (Ctr)
    {
    case 0:
        pRect->x = (SHORT)((pCcp->Cc_num >> 2) << 5);
        pRect->y = (SHORT)((pCcp->Cc_num & 3) << 6);
        break;
    case 1:
        pRect->x = pCcp->Cc_pos_x + (SHORT)((pCcp->Cc_cnt / pCcp->Cc_wait) >> 2) * 0x20;
        pRect->y = pCcp->Cc_pos_y + ((pCcp->Cc_cnt / pCcp->Cc_wait) & 3) * 0x40;
        if ((ULONG)pCcp->Cc_cnt != (ULONG)pCcp->Cc_num * pCcp->Cc_wait - 1)
        {
            pCcp->Cc_cnt++;
        }
        break;
    case TC_LOOP:
        pRect->x = pCcp->Cc_pos_x + (SHORT)((pCcp->Cc_cnt / pCcp->Cc_wait) >> 2) * 0x20;
        pRect->y = pCcp->Cc_pos_y + ((pCcp->Cc_cnt / pCcp->Cc_wait) & 3) * 0x40;
        pCcp->Cc_cnt++;
        if ((ULONG)pCcp->Cc_cnt == pCcp->Cc_num * (ULONG)pCcp->Cc_wait)
        {
            pCcp->Cc_cnt = pCcp->Cc_wait;
        }
        break;
    case 3:
        pRect->x = pCcp->Cc_pos_x + (SHORT)((pCcp->Cc_cnt / pCcp->Cc_wait) >> 2) * 0x20;
        pRect->y = pCcp->Cc_pos_y + ((pCcp->Cc_cnt / pCcp->Cc_wait) & 3) * 0x40;
        pCcp->Cc_cnt++;
        if ((ULONG)pCcp->Cc_cnt == pCcp->Cc_num * (ULONG)pCcp->Cc_wait)
        {
            pCcp->Cc_cnt -= pCcp->Cc_wait;
            pCcp->Cc_ctr = 0x44;
        }
        break;
    case 4:
        pCcp->Cc_cnt--;
        pRect->x = pCcp->Cc_pos_x + (SHORT)((pCcp->Cc_cnt / pCcp->Cc_wait) >> 2) * 0x20;
        pRect->y = pCcp->Cc_pos_y + ((pCcp->Cc_cnt / pCcp->Cc_wait) & 3) * 0x40;
        if (pCcp->Cc_cnt == pCcp->Cc_wait)
        {
            pCcp->Cc_cnt += pCcp->Cc_wait;
            pCcp->Cc_ctr = 0x43;
        }
        break;
    }
}

VOID Om_move(VOID)
{
    GLOBAL* pG = &G;         // alias for G
    OBJ_MODEL_WORK* pOm;     // current object
    OBJ_MODEL_WORK* pOm2;    // other object tested against the pushed one
    OBJ_MODEL_WORK* pHit_om; // the object the player is pushing
    ENEMY_WORK** ppEm;       // enemy list cursor (slot 0 is the player)
    SHORT Bak_pos_x;         // pushed object X before the push
    SHORT Bak_pos_z;         // pushed object Z before the push
    ULONG Hit_cnt;           // objects touching the player, then the blockers of the pushed object

    if (StopFlag(STOP_OM))
    {
        return;
    }

    Hit_cnt = 0;
    G.Status_flg &= ~STAT_OM_MOVE;
    pHit_om = NULL;
    Tex_ctr();
    Om_Jump_ck((ENEMY_WORK*)&pG->Player);

    for (pOm = pG->Ob_model; pOm != pG->pObj_work_end; pOm++)
    {
        if ((pOm->Be_flg & OM_ENABLED) != 0)
        {
            if (pOm->Id == OM_BOX)
            {
                Om_move_box(pOm);
            }
            Oma_set_ofs(pOm);
            pOm->nFloor = pOm->Pos_y / -0x708;
            if ((pG->Player.Routine_1 != PL_R1_MV_WALK) && (pG->Player.Routine_1 != PL_R1_MV_PUSH))
            {
                pOm->Push_cnt = 0;
            }

            for (ppEm = pG->pEnemy + 1; ppEm != pG->ppEnemy_end; ppEm++)
            {
                if (((*ppEm)->Be_flg & EM_BE_ENABLED) != 0)
                {
                    Oma_ck_oba(*ppEm, pOm, OMA_CK_PUSH_EM);
                }
            }

            if ((pOm->Be_flg & OM_MO) != 0)
            {
                Oma_ck_oba((ENEMY_WORK*)&pG->Player, pOm, OMA_CK_PUSH_OM);
            }
            else if (pOm != pG->Player.pOn_om)
            {
                if (Oma_ck_oba((ENEMY_WORK*)&pG->Player, pOm, OMA_CK_HIT_ONLY) != 0)
                {
                    Hit_cnt++;
                    if ((pG->Player.nFloor == pOm->nFloor) && (Oma_ck_front((ENEMY_WORK*)&pG->Player, pOm) != 0))
                    {
                        pHit_om = pOm;
                    }
                }
            }
            else
            {
                Oma_pull((ENEMY_WORK*)&pG->Player, pOm);
            }

            // an idle box starts to fall when Sca_ck_hit_om reports SCA_HIT_DROP
            if ((pOm->Id == OM_BOX) && (pOm->Routine_0 == OM_FALL_IDLE) && ((Sca_ck_hit_om(pOm, SCA_OM, SCA_NO_PUSH) & SCA_HIT_DROP) != 0))
            {
                Om_set_fall_dir(pOm);
                pOm->Routine_0 = OM_FALL_START;
            }
        }
        pOm->Water = 0;
    }

    // the player pushes one pushable object: from the 6th frame of Push_cnt the move is tested against
    // the room, enemies and other objects. the 6th frame only sets STAT_OM_MOVE and restores the
    // position, from the 7th an unblocked move is kept. a blocked move resets Push_cnt
    if ((Hit_cnt == 1) && (pHit_om != NULL))
    {
        pOm = pHit_om;
        if ((pOm->Be_flg & OM_NO_COLLISION) == 0)
        {
            if ((pOm->Be_flg & OM_PLAYER_PUSH) != 0)
            {
                Bak_pos_x = (SHORT)pOm->Pos_x;
                Bak_pos_z = (SHORT)pOm->Pos_z;
                if (5 < ++pOm->Push_cnt)
                {
                    Oma_ck_oba((ENEMY_WORK*)&pG->Player, pOm, OMA_CK_PUSH_OM);
                    if ((Sca_ck_hit_om(pOm, SCA_OM, 0) & SCA_HIT_SOLID) == 0)
                    {
                        Hit_cnt = 0;
                        for (ppEm = pG->pEnemy + 1; ppEm != pG->ppEnemy_end; ppEm++)
                        {
                            if (((*ppEm)->Be_flg & EM_BE_ENABLED) != 0)
                            {
                                Hit_cnt += Oma_ck_oba(*ppEm, pOm, OMA_CK_PUSH_OM);
                            }
                        }
                        for (pOm2 = pG->Ob_model; pOm2 != pG->pObj_work_end; pOm2++)
                        {
                            if ((pOm != pOm2) && ((pOm2->Be_flg & OM_ENABLED) != 0))
                            {
                                Hit_cnt += Oma_ck_om(pOm2, pOm);
                            }
                        }
                        if (Hit_cnt == 0)
                        {
                            G.Status_flg |= STAT_OM_MOVE;
                            if (pOm->Push_cnt != 6)
                            {
                                pOm->Push_cnt = 7;
                                goto no_push;
                            }
                            goto restore;
                        }
                    }
                    pOm->Push_cnt = 0;
                }
restore:
                pOm->Pos_x = Bak_pos_x;
                pOm->Pos_z = Bak_pos_z;
                Oma_set_ofs(pOm);
                Sca_ck_hit_om(pOm, SCA_OM, 0);
            }
        }
    }

no_push:
    for (pOm = pG->Ob_model; pOm != pG->pObj_work_end; pOm++)
    {
        if ((pOm->Be_flg & OM_ENABLED) != 0)
        {
            Oma_ck_oba((ENEMY_WORK*)&pG->Player, pOm, OMA_CK_PUSH_EM);
        }
        pOm->Sca_old_x = (SHORT)pOm->Atd[0].X;
        pOm->Sca_old_z = (SHORT)pOm->Atd[0].Z;
    }

    if (pG->Player.pOn_om == NULL)
    {
        pG->Player.Status_flg &= ~(STATUS_FLG_BIT9 | STATUS_FLG_BIT10);
    }
}

VOID Om_trans(VOID)
{
    MATRIX M;            // light / world-screen matrix
    OBJ_MODEL_WORK* pOm; // current object
    VECTOR* pV;          // object translation (Workm.t)
    PARTS_W* pP_ptr;     // the object's part, tested for the bomb effect
    UCHAR nOmodel;       // object count of the room
    ULONG Cnt;           // object index
    ULONG Toumei;        // semi-transparent flag (Attribute SEMI_ON)

    nOmodel = G.pRoom->nOmodel;
    Cnt = 0;
    while (Cnt < nOmodel)
    {
        pOm = &G.Ob_model[Cnt];
        Cnt++;

        if ((pOm->Be_flg & OM_ENABLED) == 0)
        {
            continue;
        }
        if ((pOm->Be_flg & DISP_OFF) != 0)
        {
            continue;
        }

        RotMatrix((SVECTOR*)&pOm->Cdir_x, (MATRIX*)pOm->M);
        CompM((MATRIX*)pOm->pSuper, (MATRIX*)pOm->M, &pOm->Workm);
        pV = (VECTOR*)pOm->Workm.t;

        if (pOm->Id == OM_BOX)
        {
            pOm->Workm.t[1] -= 900;
        }

        Set_light(pV);

        SetColorMatrix(&COLORMATRIX);

        MulMatrix0(&LIGHTMATRIX, &pOm->Workm, &M);
        SetLightMatrix(&M);

        CompM(&GsWSMATRIX, &pOm->Workm, &M);
        SetRotMatrix(&M);
        SetTransMatrix(&M);

        Toumei = (pOm->Attribute >> 1) & 1;

        if (pOm->Id == MIZU)
        {
            Mizu_trans(pOm, Toumei);
        }
        else if ((Hit_ck_point4(pV, G.Cccut) != 0) || ((pOm->Be_flg & OM_FORCE_DRAW) != 0))
        {
            pP_ptr = &pOm->Parts;
            if ((pP_ptr->Be_flg & PARTS_BE_BOMB) != 0)
            {
                Bomb_Parts_SortGT3((TMD_MEM*)pOm->pTmd, (POLY_GT3*)pOm->pPacket + G.Cbuf_id, pP_ptr);
                Bomb_Parts_SortGT4((TMD_MEM*)pOm->pTmd2, (POLY_GT4*)pOm->pPacket2 + G.Cbuf_id, pP_ptr);
                PartsBomb(pP_ptr)->Cnt0++;
                if (PartsBomb(pP_ptr)->Cnt0 == 30)
                {
                    pOm->Be_flg = 0;
                }
            }
            else if ((pOm->Attribute & LIGHT_OFF) != 0)
            {
                SortGT3_lno((TMD_MEM*)pOm->pTmd, (POLY_GT3*)pOm->pPacket + G.Cbuf_id, pOm->Poly_rgb, Toumei);
                SortGT4_lno((TMD_MEM*)pOm->pTmd2, (POLY_GT4*)pOm->pPacket2 + G.Cbuf_id, pOm->Poly_rgb, Toumei);
            }
            else
            {
                SortGT3_neo((TMD_MEM*)pOm->pTmd, (POLY_GT3*)pOm->pPacket + G.Cbuf_id, pOm->Poly_rgb, Toumei);
                SortGT4_neo((TMD_MEM*)pOm->pTmd2, (POLY_GT4*)pOm->pPacket2 + G.Cbuf_id, pOm->Poly_rgb, Toumei);
            }
        }

        pOm->Old_x = (SHORT)pOm->Pos_x;
        pOm->Old_y = (SHORT)pOm->Pos_y;
        pOm->Old_z = (SHORT)pOm->Pos_z;
        pOm->Old_x2 = (SHORT)pOm->Atd[0].X;
        pOm->Old_y2 = (SHORT)pOm->Atd[0].Y;
        pOm->Old_z2 = (SHORT)pOm->Atd[0].Z;
    }
}

VOID Om_move_box(OBJ_MODEL_WORK* pOm)
{
    static SHORT Pos_spd;      // horizontal speed along the fall direction
    static SHORT Pos_spd_add;  // horizontal acceleration per frame, 0 once the drop starts
    static SHORT Dir_spd;      // tilt speed
    static SHORT Dir_spd_add;  // tilt acceleration per frame
    static SHORT Fall_spd;     // vertical fall speed
    static SHORT Dir_sum;      // tilt total; the step that passes 0x400 (a quarter turn) is trimmed
    static SHORT Ground;       // ground height under the box, read when the drop starts
    static SVECTOR Add_dir;    // rotation added this frame
    static UCHAR In_water_flg; // 1 once the box has entered the water
    VECTOR Water_pos;          // write-only

    switch (pOm->Routine_0)
    {
    case OM_FALL_IDLE:
        return;

    case OM_FALL_START:
        Dir_sum = 0;
        Pos_spd = Pos_spd_add = 13;

        Dir_spd = 0;
        Dir_spd_add = 8;
        Add_dir.vx = 0;
        Add_dir.vy = 0;
        Add_dir.vz = 0;
        Fall_spd = 0;
        In_water_flg = 0;
        pOm->Routine_0 = OM_FALL_DROP;
        pOm->Routine_1 = RNO_INIT;
        // fall through

    case OM_FALL_DROP:
        pOm->Pos_x += Pos_spd * Om_fall_dir_x;
        pOm->Pos_z += Pos_spd * Om_fall_dir_z;

        if (Dir_sum < ANGLE_90)
        {
            Dir_sum += Dir_spd;
            if (Dir_sum > ANGLE_90)
            {
                Dir_spd += ANGLE_90 - Dir_sum;
            }

            Add_dir.vx = Dir_spd * -Om_fall_dir_z;
            Add_dir.vz = Om_fall_dir_x * Dir_spd;
        }
        else
        {
            Add_dir.vx = Add_dir.vz = 0;
        }
        Dir_spd += Dir_spd_add;
        Pos_spd += Pos_spd_add;

        pOm->Routine_1++;
        if (pOm->Routine_1 >= OM_FALL_TIP_FRAMES)
        {
            Pos_spd_add = 0;

            pOm->Pos_y += Fall_spd;
            Fall_spd += 160;

            if (pOm->Routine_1 == OM_FALL_TIP_FRAMES)
            {
                // three arguments only (SCA_TU_GROUND_ALT_DECL declaration): Mode is never set
                Ground = Sca_get_ground((VECTOR*)pOm->Atd, 450, SCA_OM);
                pOm->Old_x = pOm->Pos_x;
                pOm->Old_z = pOm->Pos_z;
                pOm->nFloor = Ground / -1800;
            }

            if (In_water_flg == 0 && pOm->Water)
            {
                if (pOm->Water < pOm->Pos_y)
                {
                    In_water_flg = 1;

                    Water_pos.vy = pOm->Pos_y;
                    Water_pos.vx = pOm->Pos_x + 900;
                    Water_pos.vz = pOm->Pos_z + 900;

                    Water_pos.vz = pOm->Pos_z + 225;

                    Water_pos.vz = pOm->Pos_z - 225;

                    Water_pos.vz = pOm->Pos_z - 900;

                    Water_pos.vx = pOm->Pos_x + 225;
                    Water_pos.vz = pOm->Pos_z + 900;

                    Water_pos.vz = pOm->Pos_z - 900;

                    Water_pos.vx = pOm->Pos_x - 225;
                    Water_pos.vz = pOm->Pos_z + 900;

                    Water_pos.vz = pOm->Pos_z - 900;

                    Water_pos.vx = pOm->Pos_x - 900;
                    Water_pos.vz = pOm->Pos_z + 900;

                    Water_pos.vz = pOm->Pos_z + 225;

                    Water_pos.vz = pOm->Pos_z - 225;

                    Water_pos.vz = pOm->Pos_z - 900;
                }
            }

            if (Ground < pOm->Pos_y)
            {
                pOm->Pos_y = Ground;

                pOm->Routine_0 = OM_FALL_BOUNCE;
            }

            break;
        }
        else
        {
            pOm->Pos_y += (SHORT)(Pos_spd / 3);
        }
        break;

    case OM_FALL_BOUNCE:     // bounce up
        pOm->Pos_y -= 30;
        pOm->Pos_x += Om_fall_dir_x * 20;
        pOm->Pos_z += Om_fall_dir_z * 20;

        Add_dir.vx = -(Om_fall_dir_z * 30);
        Add_dir.vz = Om_fall_dir_x * 30;

        pOm->Routine_0++;
        break;

    case OM_FALL_SETTLE:     // settle
        pOm->Pos_y += 30;
        pOm->Pos_x += Om_fall_dir_x * 20;
        pOm->Pos_z += Om_fall_dir_z * 20;
        Add_dir.vx = Om_fall_dir_z * 30;
        Add_dir.vz = -(Om_fall_dir_x * 30);

        pOm->Routine_0 = OM_FALL_IDLE;
    }

    Rot_add_matrix(&pOm->Pos_x, &pOm->Cdir_x, (MATRIX*)pOm->M, &Add_dir);
}

VOID Om_set_fall_dir(OBJ_MODEL_WORK* pOm)
{
    SHORT Dx; // object X minus player X
    SHORT Dz; // object Z minus player Z

    Dx = (SHORT)(pOm->Pos_x - G.Player.Pos_x);
    Dz = (SHORT)(pOm->Pos_z - G.Player.Pos_z);
    if (((Dx >= 0) ? Dx : -Dx) < 900)
    {
        Om_fall_dir_x = 0;
        Om_fall_dir_z = (Dz >> 15) | 1;
    }
    else
    {
        Om_fall_dir_z = 0;
        Om_fall_dir_x = (Dx >> 15) | 1;
    }
    Om_fall_old_dir_x = pOm->Cdir_x;
    Om_fall_old_dir_z = pOm->Cdir_z;
}

ULONG Ob_test_load2(VOID)
{
    UCHAR tim_file[31] = "d:/bio2/room/data/tetubox1.tim";    // debug TIM path, only used by the dead PCopen
    UCHAR tmd_file[31] = "d:/bio2/room/data/tetubox1.tm2";    // debug TMD path, unused

    return;

    // dead code kept for the 16-byte outgoing-argument frame it reserves
    PCopen((CHAR*)tim_file, 0, 0);
}

VOID Oma_set_ofs(OBJ_MODEL_WORK* pOm)
{
    if ((pOm->Cdir_y & ANGLE_90) != 0)
    {
        pOm->Atd[0].Atw_x = pOm->Atd[0].Ofs_z;
        pOm->Atd[0].Atw_z = pOm->Atd[0].Ofs_x;
        pOm->Atd[0].W = pOm->Atd[0].At_d;
        pOm->Atd[0].D = pOm->Atd[0].At_w;
    }
    else
    {
        pOm->Atd[0].Atw_x = pOm->Atd[0].Ofs_x;
        pOm->Atd[0].Atw_z = pOm->Atd[0].Ofs_z;
        pOm->Atd[0].W = pOm->Atd[0].At_w;
        pOm->Atd[0].D = pOm->Atd[0].At_d;
    }
    pOm->Atd[0].X = pOm->Pos_x + pOm->Atd[0].Atw_x;
    pOm->Atd[0].Y = pOm->Pos_y + pOm->Atd[0].Ofs_y;
    pOm->Atd[0].Z = pOm->Pos_z + pOm->Atd[0].Atw_z;
}

VOID Om_explosion_set(OBJ_MODEL_WORK* pOm)
{
    PartsBomb(&pOm->Parts)->Cnt0 = 0x8000;
    PartsBomb(&pOm->Parts)->V0_y = -10;
    pOm->Parts.Be_flg |= PARTS_BE_BIT1 | PARTS_BE_BOMB | PARTS_BE_KEEP_WORKM;
    pOm->Parts.Poly_rgb = 0x404040;
    PartsBomb(&pOm->Parts)->V0_z = 0;
    PartsBomb(&pOm->Parts)->G = 0;
    PartsBomb(&pOm->Parts)->Gxz = 0;
    PartsBomb(&pOm->Parts)->V0_x = pOm->Cdir_y + ANGLE_180;
}
