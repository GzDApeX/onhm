// ==== QuestionAcceptLottoItem @ 1002d2674 ====

/* QuestionAcceptLottoItem(void*) */

void QuestionAcceptLottoItem(void *param_1)

{
  long lVar1;
  uint uVar2;
  int iVar3;
  undefined *puVar4;
  STOREM *pSVar5;
  char *pcVar6;
  undefined8 *puVar7;
  long lVar8;
  long lVar9;
  ulong in_stack_fffffffffffffd70;
  undefined8 local_250;
  undefined8 uStack_248;
  undefined8 uStack_240;
  undefined8 uStack_238;
  undefined8 local_230;
  undefined8 uStack_228;
  undefined8 uStack_220;
  undefined8 uStack_218;
  undefined8 local_210;
  undefined8 uStack_208;
  undefined8 uStack_200;
  undefined8 uStack_1f8;
  undefined8 local_1f0;
  undefined8 uStack_1e8;
  undefined8 uStack_1e0;
  undefined8 uStack_1d8;
  undefined8 local_1d0;
  undefined8 uStack_1c8;
  undefined8 uStack_1c0;
  undefined8 uStack_1b8;
  undefined8 local_1b0;
  undefined8 uStack_1a8;
  undefined8 uStack_1a0;
  undefined8 uStack_198;
  undefined8 local_190;
  undefined8 uStack_188;
  undefined8 uStack_180;
  undefined8 uStack_178;
  undefined8 local_170;
  undefined8 uStack_168;
  undefined8 uStack_160;
  undefined8 uStack_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined8 uStack_140;
  undefined8 uStack_138;
  undefined8 local_130;
  undefined8 uStack_128;
  undefined8 uStack_120;
  undefined8 uStack_118;
  undefined8 local_110;
  undefined8 uStack_108;
  undefined8 uStack_100;
  undefined8 uStack_f8;
  undefined8 local_f0;
  undefined8 uStack_e8;
  undefined8 uStack_e0;
  undefined8 uStack_d8;
  undefined8 local_d0;
  undefined8 uStack_c8;
  undefined8 uStack_c0;
  undefined8 uStack_b8;
  undefined8 local_b0;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined8 uStack_98;
  undefined8 local_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  undefined8 uStack_78;
  undefined8 local_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined8 uStack_58;
  long local_48;
  
  puVar4 = PTR_s_instance_100f7dba0;
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  iVar3 = *(int *)param_1;
  lVar8 = *(long *)PTR_s_instance_100f7dba0;
  if (lVar8 == 0) {
    pSVar5 = operator_new(0x6f8);
    STOREM::STOREM(pSVar5);
    (**(code **)(*(long *)pSVar5 + 0x10))(pSVar5,0);
    lVar8 = *(long *)puVar4;
    if (lVar8 == 0) {
      pSVar5 = operator_new(0x6f8);
      STOREM::STOREM(pSVar5);
      (**(code **)(*(long *)pSVar5 + 0x10))(pSVar5,0);
      lVar8 = *(long *)(pSVar5 + 0x240);
      goto joined_r0x0001002d26e4;
    }
  }
  lVar8 = *(long *)(lVar8 + 0x240);
joined_r0x0001002d26e4:
  if (lVar8 != 0) {
    CStoreLotto::SetEffectState((CStoreLotto *)(lVar8 + 0x338),0);
    if (iVar3 == 0x22) {
      CGameSession::SendAcceptLottoItem
                (*(CGameSession **)PTR_s_instance_100f7da70,*(uint *)(lVar8 + 0x8c0),true);
      *(undefined8 *)(lVar8 + 0x8c0) = 0;
      *(undefined4 *)(lVar8 + 0x8c8) = 0xffffffff;
    }
    else {
      lVar9 = *(long *)(*(long *)(lVar8 + 0x340) + 0x260);
      if (lVar9 != 0) {
        uStack_68 = 0;
        local_70 = 0;
        uStack_58 = 0;
        uStack_60 = 0;
        uStack_88 = 0;
        local_90 = 0;
        uStack_78 = 0;
        uStack_80 = 0;
        uStack_a8 = 0;
        local_b0 = 0;
        uStack_98 = 0;
        uStack_a0 = 0;
        uStack_c8 = 0;
        local_d0 = 0;
        uStack_b8 = 0;
        uStack_c0 = 0;
        uStack_e8 = 0;
        local_f0 = 0;
        uStack_d8 = 0;
        uStack_e0 = 0;
        uStack_108 = 0;
        local_110 = 0;
        uStack_f8 = 0;
        uStack_100 = 0;
        uStack_128 = 0;
        local_130 = 0;
        uStack_118 = 0;
        uStack_120 = 0;
        uStack_148 = 0;
        local_150 = 0;
        uStack_138 = 0;
        uStack_140 = 0;
        uStack_168 = 0;
        local_170 = 0;
        uStack_158 = 0;
        uStack_160 = 0;
        uStack_188 = 0;
        local_190 = 0;
        uStack_178 = 0;
        uStack_180 = 0;
        uStack_1a8 = 0;
        local_1b0 = 0;
        uStack_198 = 0;
        uStack_1a0 = 0;
        uStack_1c8 = 0;
        local_1d0 = 0;
        uStack_1b8 = 0;
        uStack_1c0 = 0;
        uStack_1e8 = 0;
        local_1f0 = 0;
        uStack_1d8 = 0;
        uStack_1e0 = 0;
        uStack_208 = 0;
        local_210 = 0;
        uStack_1f8 = 0;
        uStack_200 = 0;
        uStack_228 = 0;
        local_230 = 0;
        uStack_218 = 0;
        uStack_220 = 0;
        uStack_248 = 0;
        local_250 = 0;
        uStack_238 = 0;
        uStack_240 = 0;
        lVar1 = lVar8 + (long)*(int *)(lVar8 + 0x8c8) * 4;
        if (*(int *)(lVar1 + 0x84c) == 0) {
          pcVar6 = (char *)CStringManager::GetString(0x635);
        }
        else if (*(int *)(lVar1 + 0x864) == 5) {
          pcVar6 = (char *)CStringManager::GetString(0x633);
          in_stack_fffffffffffffd70 =
               (ulong)*(uint *)(lVar8 + (long)*(int *)(lVar8 + 0x8c8) * 4 + 0x858);
        }
        else {
          uVar2 = *(int *)(lVar1 + 0x858) / 10000;
          if (0 < *(int *)(lVar1 + 0x858) % 10000) {
            uVar2 = uVar2 + 1;
          }
          in_stack_fffffffffffffd70 = (ulong)uVar2;
          pcVar6 = (char *)CStringManager::GetString(0x634);
        }
        _snprintf((char *)&local_250,0x200,pcVar6);
        puVar7 = operator_new(0x10);
        *puVar7 = &PTR_FUN_100e75ff0;
        puVar7[1] = QuestionOpenLottoBox;
        DlgMsgBox::ShowMsg(lVar9,&local_250,puVar7,6,2,0,0,1,
                           CONCAT62((uint6)(in_stack_fffffffffffffd70 >> 0x10) & 0xffffffffff00,1),
                           "","",0,0x10,DAT_100fecd70,DAT_100fecd70,0);
      }
    }
  }
  *(undefined4 *)param_1 = 0x68;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
