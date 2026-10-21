// ==== SetItem @ 1003172f4 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DlgTrade::SetItem(int, int, int) */

ushort __thiscall DlgTrade::SetItem(DlgTrade *this,int param_1,int param_2,int param_3)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined *puVar3;
  bool bVar4;
  int iVar5;
  long lVar6;
  long lVar7;
  long lVar8;
  char *pcVar9;
  uint uVar10;
  Item *this_00;
  long lVar11;
  int *piVar12;
  ushort uVar13;
  int iVar14;
  undefined8 uVar15;
  int iVar19;
  undefined1 auVar16 [12];
  undefined1 auVar17 [16];
  short sVar20;
  int iVar21;
  undefined8 uVar22;
  float fVar23;
  byte local_b0;
  byte bStack_ac;
  byte bStack_a9;
  byte bStack_a8;
  byte bStack_a7;
  byte bStack_a6;
  byte bStack_a5;
  byte bStack_a4;
  byte bStack_a3;
  byte bStack_a2;
  byte bStack_a1;
  float local_80;
  undefined1 auVar18 [16];
  
  puVar3 = PTR_s_instance_100f7dbe0;
  lVar6 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (((((*(byte *)(lVar6 + 0x8990) & 1) == 0) &&
       (lVar7 = ObjectMgr::GetHero(*(ObjectMgr **)puVar3), (*(byte *)(lVar7 + 0x89d8) & 1) == 0)) &&
      (lVar7 = ObjectMgr::GetHero(*(ObjectMgr **)puVar3), uVar2 = _UNK_100d11b48,
      uVar1 = _DAT_100d11b40, (uint)param_1 < 0x1d1)) &&
     (this_00 = *(Item **)(*(long *)(lVar7 + 0x8900) + (ulong)(uint)param_1 * 8 + 0x70),
     this_00 != (Item *)0x0)) {
    if (*(int *)(lVar6 + 0x892c) == param_1) {
      bVar4 = false;
      uVar10 = 0;
    }
    else if (*(int *)(lVar6 + 0x8930) == param_1) {
      bVar4 = false;
      uVar10 = 1;
    }
    else if (*(int *)(lVar6 + 0x8934) == param_1) {
      bVar4 = false;
      uVar10 = 2;
    }
    else if (*(int *)(lVar6 + 0x8938) == param_1) {
      bVar4 = false;
      uVar10 = 3;
    }
    else if (*(int *)(lVar6 + 0x893c) == param_1) {
      bVar4 = false;
      uVar10 = 4;
    }
    else {
      bVar4 = *(int *)(lVar6 + 0x8940) != param_1;
      uVar10 = 0;
      if (!bVar4) {
        uVar10 = 5;
      }
    }
    lVar7 = 0;
    auVar17._0_8_ = CONCAT44(param_3,param_2);
    auVar17._8_8_ = auVar17._0_8_;
    lVar11 = 8;
    uVar22 = NEON_fmov(0x41a00000,4);
    auVar17 = NEON_ext(auVar17,auVar17,8,1);
    piVar12 = (int *)(lVar6 + 0x892c);
    do {
      lVar8 = gameswf::character::get_world_matrix(*(character **)(*(long *)(this + 0x348) + lVar7))
      ;
      uVar15 = *(undefined8 *)(lVar8 + 8);
      lVar8 = gameswf::character::get_world_matrix(*(character **)(*(long *)(this + 0x348) + lVar7))
      ;
      local_80 = (float)uVar15;
      fVar23 = (float)((ulong)uVar22 >> 0x20);
      iVar14 = (int)(local_80 / (float)uVar22 + 0.5);
      iVar19 = (int)(*(float *)(lVar8 + 0x14) / fVar23 + 0.5);
      sVar20 = -(ushort)(iVar14 <= param_2);
      iVar21 = -(uint)(iVar19 <= param_3);
      iVar14 = -(uint)(auVar17._0_4_ <=
                      (int)((*(float *)(this + 0x3ac) - *(float *)(this + 0x3a8)) / (float)uVar22 +
                           0.5) + iVar14);
      iVar19 = -(uint)(auVar17._4_4_ <=
                      (int)((*(float *)(this + 0x3b4) - *(float *)(this + 0x3b0)) / fVar23 + 0.5) +
                      iVar19);
      uVar13 = NEON_uminv(CONCAT26((short)iVar19,
                                   CONCAT24((short)iVar14,CONCAT22((short)iVar21,sVar20))),2);
      if ((uVar13 & 1) != 0) {
        *(undefined1 *)(*(long *)(*(long *)(this + 0x348) + lVar7 + 8) + 0x103) = 0;
        *(undefined8 *)(this + 0x2d0) = 0;
        if (*(int *)(this_00 + 0x2c) == 10) {
          ObjectMgr::GetHero(*(ObjectMgr **)puVar3);
          iVar5 = 0x302;
        }
        else {
          iVar5 = Item::IsBinded(this_00);
          if (iVar5 == 0) {
            lVar8 = *(long *)(this + 0x360);
            *(ulong *)(lVar8 + lVar11) = (ulong)*(uint *)(this_00 + 0x24);
            *piVar12 = param_1;
            if (uVar10 * 0x58 == (int)lVar7) {
              bVar4 = true;
            }
            if (!bVar4) {
              *(undefined8 *)(lVar8 + (ulong)uVar10 * 0x10 + 8) = 0;
              ((int *)(lVar6 + 0x892c))[uVar10] = -1;
            }
            CGameSession::SendPlayerTradeUpdate(*(CGameSession **)PTR_s_instance_100f7da70);
            UpdateItem(this);
            uVar13 = 1;
            break;
          }
          ObjectMgr::GetHero(*(ObjectMgr **)puVar3);
          iVar5 = 0x206f;
        }
        pcVar9 = (char *)CStringManager::GetString(iVar5);
        Hero::ReportError(pcVar9,0);
        uVar13 = 0;
        break;
      }
      lVar7 = lVar7 + 0x58;
      piVar12 = piVar12 + 1;
      lVar11 = lVar11 + 0x10;
    } while (lVar7 != 0x210);
    local_b0 = (byte)uVar1;
    bStack_ac = (byte)((ulong)uVar1 >> 0x20);
    bStack_a9 = (byte)((ulong)uVar1 >> 0x38);
    bStack_a8 = (byte)uVar2;
    bStack_a7 = (byte)((ulong)uVar2 >> 8);
    bStack_a6 = (byte)((ulong)uVar2 >> 0x10);
    bStack_a5 = (byte)((ulong)uVar2 >> 0x18);
    bStack_a4 = (byte)((ulong)uVar2 >> 0x20);
    bStack_a3 = (byte)((ulong)uVar2 >> 0x28);
    bStack_a2 = (byte)((ulong)uVar2 >> 0x30);
    bStack_a1 = (byte)((ulong)uVar2 >> 0x38);
    uVar10 = (uint)((byte)sVar20 & local_b0);
    auVar16._0_8_ =
         CONCAT17((byte)((uint)iVar21 >> 0x18) & bStack_a9,
                  (uint7)CONCAT14((byte)iVar21 & bStack_ac,uVar10));
    auVar16[8] = (byte)iVar14 & bStack_a8;
    auVar16[9] = (byte)((uint)iVar14 >> 8) & bStack_a7;
    auVar16[10] = (byte)((uint)iVar14 >> 0x10) & bStack_a6;
    auVar16[0xb] = (byte)((uint)iVar14 >> 0x18) & bStack_a5;
    auVar18[0xc] = (byte)iVar19 & bStack_a4;
    auVar18._0_12_ = auVar16;
    auVar18[0xd] = (byte)((uint)iVar19 >> 8) & bStack_a3;
    auVar18[0xe] = (byte)((uint)iVar19 >> 0x10) & bStack_a2;
    auVar18[0xf] = (byte)((uint)iVar19 >> 0x18) & bStack_a1;
    uVar13 = ((uVar10 + (int)((ulong)auVar16._0_8_ >> 0x20) + auVar16._8_4_ + auVar18._12_4_ ^
              0xffffffff) & 0xf) == 0 & uVar13;
  }
  else {
    uVar13 = 0;
  }
  return uVar13;
}
