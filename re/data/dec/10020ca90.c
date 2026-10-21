// ==== onClicked @ 10020ca90 ====

/* DlgDailyBonus::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void __thiscall
DlgDailyBonus::onClicked
          (DlgDailyBonus *this,char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  char *pcVar1;
  undefined8 uVar2;
  int iVar3;
  int iVar4;
  DlgDailyBonus *pDVar5;
  ulong uVar6;
  undefined8 uVar7;
  undefined1 auVar8 [16];
  char acStack_438 [1024];
  long local_38;
  
  auVar8._8_8_ = param_1;
  auVar8._0_8_ = this;
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (param_2 == *(character **)(this + 0x148)) {
    if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
                    /* WARNING: Could not recover jumptable at 0x00010020cc58. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(*(long *)this + 0x88))(this,0,1);
      return;
    }
    goto LAB_10020cd38;
  }
  if ((int)s_dailyBonusDays < 1) {
LAB_10020cbb4:
    iVar4 = 6;
    if (param_2 != *(character **)(this + 0x360)) {
      iVar4 = -1;
    }
  }
  else {
    iVar4 = -(uint)(param_2 != *(character **)(this + 0x330) &&
                   param_2 != *(character **)(this + 600));
    if (s_dailyBonusDays != 1) {
      if (param_2 == *(character **)(this + 0x260) || param_2 == *(character **)(this + 0x338)) {
        iVar4 = 1;
      }
      if (s_dailyBonusDays != 2) {
        iVar3 = 2;
        if (param_2 != *(character **)(this + 0x268) && param_2 != *(character **)(this + 0x340)) {
          iVar3 = iVar4;
        }
        iVar4 = iVar3;
        if (s_dailyBonusDays != 3) {
          iVar4 = 3;
          if (param_2 != *(character **)(this + 0x270) && param_2 != *(character **)(this + 0x348))
          {
            iVar4 = iVar3;
          }
          if (s_dailyBonusDays != 4) {
            iVar3 = 4;
            if (param_2 != *(character **)(this + 0x278) && param_2 != *(character **)(this + 0x350)
               ) {
              iVar3 = iVar4;
            }
            iVar4 = iVar3;
            if (s_dailyBonusDays != 5) {
              iVar4 = 5;
              if (param_2 != *(character **)(this + 0x280) &&
                  param_2 != *(character **)(this + 0x358)) {
                iVar4 = iVar3;
              }
              if (s_dailyBonusDays != 6) {
                uVar6 = 6;
                pDVar5 = this + 0x360;
                iVar3 = iVar4;
                do {
                  iVar4 = (int)uVar6;
                  if (param_2 != *(character **)pDVar5) {
                    iVar4 = iVar3;
                  }
                  uVar6 = uVar6 + 1;
                  pDVar5 = pDVar5 + 8;
                  iVar3 = iVar4;
                } while (s_dailyBonusDays != uVar6);
              }
            }
          }
        }
      }
    }
    if (iVar4 == -1) goto LAB_10020cbb4;
  }
  if ((s_dailyBonusDays == 7) || (iVar4 != 6)) {
    if (iVar4 != -1) {
      uVar7 = *(undefined8 *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
      iVar3 = 0x6d5;
      if (iVar4 == s_dailyBonusDays - 1) {
        iVar3 = 0x6d6;
      }
      pcVar1 = (char *)CStringManager::GetString(iVar3);
      uVar2 = Item::GetName((Item *)(&s_pItemProtoDailyBonus + (long)iVar4 * 0x100));
      _sprintf(acStack_438,pcVar1);
      auVar8 = DlgMsgBox::ShowMsg(uVar7,acStack_438,0,10,2,3,0,0,
                                  CONCAT62((uint6)((ulong)uVar2 >> 0x10) & 0xffffffffff00,1),"","",0
                                  ,0x10,DAT_100fe69a0,DAT_100fe69a0,0);
    }
  }
  else {
    *(undefined1 *)(*(long *)(this + 0x2b8) + 0x103) = 1;
    auVar8 = DlgItemInfo::SetItemInfoAndShow
                       (*(DlgItemInfo **)(*(long *)PTR_s_instance_100f7db78 + 800),
                        (Item *)&DAT_100fd6f10,(int)*(float *)param_4,(int)*(float *)(param_4 + 4),
                        false,(_func_void_void_ptr *)0x0,(void *)0x0,(_func_void_void_ptr *)0x0,
                        (void *)0x0);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
LAB_10020cd38:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail(auVar8._0_8_,auVar8._8_8_);
}
