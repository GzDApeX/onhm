// ==== RerollCurrencyIcon @ 10025f798 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DlgPersonalLoot::RerollCurrencyIcon() */

long * __thiscall DlgPersonalLoot::RerollCurrencyIcon(DlgPersonalLoot *this)

{
  char cVar1;
  int iVar2;
  long *plVar3;
  int *piVar4;
  long *plVar5;
  long *plVar6;
  float fVar7;
  float fVar9;
  undefined1 auVar8 [16];
  uint uVar10;
  int iVar13;
  int iVar14;
  undefined1 auVar15 [16];
  undefined1 auVar16 [16];
  undefined1 auStack_70 [32];
  undefined1 auStack_50 [16];
  undefined1 local_40 [16];
  undefined1 auVar11 [12];
  undefined1 auVar12 [16];
  
  if (*(character **)(this + 8) != (character *)0x0) {
    plVar3 = (long *)RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),
                                    "groupwinlist.rerollCurrencyIcon",*(character **)(this + 8));
    if (plVar3 != (long *)0x0) {
      return plVar3;
    }
    if (*(character **)(this + 8) != (character *)0x0) {
      plVar3 = (long *)RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),
                                      "groupwinlist.textreroll",*(character **)(this + 8));
      if (plVar3 == (long *)0x0) {
        return (long *)0x0;
      }
      plVar6 = (long *)plVar3[0xf];
      if (plVar6 != (long *)0x0) {
        piVar4 = (int *)plVar3[0xe];
        if ((*(byte *)(piVar4 + 1) & 1) == 0) {
          iVar2 = *piVar4;
          *piVar4 = iVar2 + -1;
          if (iVar2 + -1 == 0) {
            gameswf::free_internal(piVar4,0);
          }
          plVar3[0xe] = 0;
          plVar3[0xf] = 0;
          return (long *)0x0;
        }
        iVar2 = (**(code **)(*plVar6 + 0x10))(plVar6,2);
        if (iVar2 != 0) {
          plVar5 = (long *)gameswf::display_list::get_character_at_depth
                                     ((display_list *)(plVar6 + 0x24),
                                      *(ushort *)((long)plVar3 + 0xfc) + 1);
          if (plVar5 == (long *)0x0) {
            return (long *)0x0;
          }
          if ((long *)plVar5[0xf] != (long *)0x0) {
            piVar4 = (int *)plVar5[0xe];
            if ((*(byte *)(piVar4 + 1) & 1) == 0) {
              iVar2 = *piVar4;
              *piVar4 = iVar2 + -1;
              if (iVar2 + -1 == 0) {
                gameswf::free_internal(piVar4,0);
              }
              plVar5[0xe] = 0;
              plVar5[0xf] = 0;
              return (long *)0x0;
            }
            if ((long *)plVar5[0xf] == plVar6) {
              cVar1 = (char)plVar5[0x10];
              iVar2 = (int)cVar1;
              if (cVar1 == -1) {
                iVar2 = *(int *)((long)plVar5 + 0x84);
              }
              if (iVar2 == 1) {
                (**(code **)(*plVar5 + 0x260))(plVar5,local_40);
                (**(code **)(*plVar3 + 0x260))(plVar3,auStack_50);
                auVar8 = NEON_ext(local_40,local_40,8,1);
                fVar7 = auVar8._4_4_ - auVar8._0_4_;
                fVar9 = local_40._4_4_ - local_40._0_4_;
                auVar8._4_4_ = fVar9;
                auVar8._0_4_ = fVar7;
                if (fVar9 <= 0.0) {
                  return (long *)0x0;
                }
                auVar15._4_12_ = local_40._4_12_;
                auVar15._0_4_ = local_40._12_4_;
                auVar16._4_4_ = local_40._12_4_;
                auVar16._0_4_ = local_40._4_4_;
                auVar16._8_4_ = SUB84(auStack_50._8_8_,4);
                auVar16._12_4_ = 0;
                auVar16 = NEON_ext(auVar16,auVar15,8,1);
                auVar8._8_4_ = fVar7;
                auVar8._12_4_ = fVar9;
                auVar8 = NEON_rev64(auVar8,4);
                iVar2 = -(uint)((auVar16._0_4_ - (float)auStack_50._8_8_) *
                                (float)((ulong)_DAT_100d13510 >> 0x20) < auVar8._4_4_);
                iVar13 = -(uint)((auVar16._8_4_ - local_40._8_4_) * (float)_UNK_100d13518 <
                                auVar8._8_4_);
                iVar14 = -(uint)((auVar16._12_4_ - local_40._0_4_) *
                                 (float)((ulong)_UNK_100d13518 >> 0x20) < auVar8._12_4_);
                uVar10 = (uint)(byte)(-((auVar16._0_4_ - (float)auStack_50._8_8_) *
                                        (float)_DAT_100d13510 < auVar8._0_4_) & (byte)_DAT_100d11b40
                                     );
                auVar11._0_8_ =
                     CONCAT17((byte)((uint)iVar2 >> 0x18) & (byte)((ulong)_DAT_100d11b40 >> 0x38),
                              (uint7)CONCAT14((byte)iVar2 & (byte)((ulong)_DAT_100d11b40 >> 0x20),
                                              uVar10));
                auVar11[8] = (byte)iVar13 & (byte)_UNK_100d11b48;
                auVar11[9] = (byte)((uint)iVar13 >> 8) & (byte)((ulong)_UNK_100d11b48 >> 8);
                auVar11[10] = (byte)((uint)iVar13 >> 0x10) & (byte)((ulong)_UNK_100d11b48 >> 0x10);
                auVar11[0xb] = (byte)((uint)iVar13 >> 0x18) & (byte)((ulong)_UNK_100d11b48 >> 0x18);
                auVar12[0xc] = (byte)iVar14 & (byte)((ulong)_UNK_100d11b48 >> 0x20);
                auVar12._0_12_ = auVar11;
                auVar12[0xd] = (byte)((uint)iVar14 >> 8) & (byte)((ulong)_UNK_100d11b48 >> 0x28);
                auVar12[0xe] = (byte)((uint)iVar14 >> 0x10) & (byte)((ulong)_UNK_100d11b48 >> 0x30);
                auVar12[0xf] = (byte)((uint)iVar14 >> 0x18) & (byte)((ulong)_UNK_100d11b48 >> 0x38);
                if ((uVar10 + (int)((ulong)auVar11._0_8_ >> 0x20) + auVar11._8_4_ + auVar12._12_4_ &
                    0xf) != 0) {
                  return (long *)0x0;
                }
                if (fVar7 <= 0.0) {
                  return (long *)0x0;
                }
                FUN_100194b68(auStack_70,"rerollCurrencyIcon");
                FUN_100194ddc(plVar5 + 0x10,auStack_70);
                FUN_1001815a8(auStack_70);
                return plVar5;
              }
            }
          }
        }
      }
    }
  }
  return (long *)0x0;
}
