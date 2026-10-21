// ==== onClicked @ 100265d98 ====

/* DlgLootAssign::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgLootAssign::onClicked(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  uint uVar1;
  int iVar2;
  long *plVar3;
  ulong uVar4;
  ulong uVar5;
  long lVar6;
  
  uVar5 = (ulong)(uint)param_3;
  if ((*(long **)(param_1 + 0x20) == (long *)0x0) ||
     (iVar2 = (**(code **)(**(long **)(param_1 + 0x20) + 0x60))(), iVar2 != 0)) {
    if (uVar5 == *(ulong *)(param_1 + 0x260)) {
LAB_100265ea4:
                    /* WARNING: Could not recover jumptable at 0x000100265ec0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(*(long *)param_1 + 0x88))(param_1,0,1);
      return;
    }
    if (((param_1[0x2c0] & 1U) == 0) &&
       ((plVar3 = *(long **)(param_1 + 0x18), plVar3 == (long *)0x0 ||
        (uVar4 = (**(code **)(*plVar3 + 0x80))(plVar3,1), (uVar4 & 1) == 0)))) {
      lVar6 = *(long *)(param_1 + 0x278);
      if (*(ulong *)(lVar6 + 8) != uVar5) {
        if (*(ulong *)(lVar6 + 0x20) == uVar5) {
          lVar6 = lVar6 + 0x18;
        }
        else if (*(ulong *)(lVar6 + 0x38) == uVar5) {
          lVar6 = lVar6 + 0x30;
        }
        else if (*(ulong *)(lVar6 + 0x50) == uVar5) {
          lVar6 = lVar6 + 0x48;
        }
        else if (*(ulong *)(lVar6 + 0x68) == uVar5) {
          lVar6 = lVar6 + 0x60;
        }
        else {
          if (*(ulong *)(lVar6 + 0x80) != uVar5) {
            return;
          }
          lVar6 = lVar6 + 0x78;
        }
      }
      uVar1 = *(uint *)(lVar6 + 0x10);
      if ((-1 < (int)uVar1) &&
         ((int)uVar1 < (int)((ulong)(*(long *)(param_1 + 0x298) - *(long *)(param_1 + 0x290)) >> 5))
         ) {
        CGameSession::SendAllotItemToPlayer
                  (*(CGameSession **)PTR_s_instance_100f7da70,*(ulonglong *)(param_1 + 0x2f8),
                   *(ulonglong *)(*(long *)(param_1 + 0x290) + (ulong)uVar1 * 0x20),
                   *(int *)(param_1 + 0x300));
        goto LAB_100265ea4;
      }
    }
  }
  return;
}
