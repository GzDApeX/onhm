// ==== BidItem @ 1001c3f04 ====

/* DlgAuction::BidItem(unsigned int) */

void __thiscall DlgAuction::BidItem(DlgAuction *this,uint param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  Hero *pHVar5;
  undefined8 *puVar6;
  STOREM *this_00;
  char *pcVar7;
  uint uVar8;
  ulong uVar9;
  DlgStore *pDVar10;
  undefined8 uVar11;
  undefined8 uVar12;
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
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  pHVar5 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  uVar4 = Hero::GetMoney(pHVar5,0);
  uVar9 = (ulong)*(uint *)(pHVar5 + 0x7eb4);
  if (0 < (int)*(uint *)(pHVar5 + 0x7eb4)) {
    pHVar5 = pHVar5 + 0x778;
    do {
      if (*(uint *)(pHVar5 + -0x28) == param_1) {
        uVar8 = *(uint *)(pHVar5 + -0x14);
        if (*(int *)pHVar5 != 0) {
          uVar1 = (uint)((ulong)uVar8 * 0x8cccccccd >> 0x23);
          if (uVar1 <= uVar8 + 100) {
            uVar1 = uVar8 + 100;
          }
          uVar3 = *(uint *)(pHVar5 + -0x10);
          uVar2 = uVar1;
          if (uVar3 <= uVar1) {
            uVar2 = uVar3;
          }
          uVar8 = uVar1;
          if (uVar3 != 0) {
            uVar8 = uVar2;
          }
        }
        if (uVar4 < uVar8) {
          if (*(long *)PTR_s_instance_100f7dba0 == 0) {
            this_00 = operator_new(0x6f8);
            STOREM::STOREM(this_00);
            (**(code **)(*(long *)this_00 + 0x10))(this_00,0);
            pDVar10 = *(DlgStore **)(this_00 + 0x240);
          }
          else {
            pDVar10 = *(DlgStore **)(*(long *)PTR_s_instance_100f7dba0 + 0x240);
          }
          if (pDVar10 != (DlgStore *)0x0) {
            pcVar7 = (char *)CStringManager::GetString(0x2093);
            _sprintf((char *)&local_250,pcVar7);
            DlgStore::ShowMsgToOpenStore(pDVar10,&local_250,3);
          }
        }
        else {
          *(uint *)(this + 0x2d8) = param_1;
          *(uint *)(this + 0x2dc) = uVar8;
          uVar11 = *(undefined8 *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
          uStack_68 = 0;
          local_70 = 0;
          uStack_58 = 0;
          uStack_60 = 0;
          uVar12 = 0;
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
          pcVar7 = (char *)CStringManager::GetString(0x549);
          _snprintf((char *)&local_250,0x200,pcVar7);
          puVar6 = operator_new(0x28);
          *puVar6 = &PTR_FUN_100e7dba8;
          puVar6[1] = MessageBoxCallback;
          puVar6[2] = 0;
          puVar6[3] = this;
          *(undefined4 *)(puVar6 + 4) = 0;
          DlgMsgBox::ShowMsg(uVar11,&local_250,puVar6,6,2,0,0,0,
                             CONCAT62((uint6)((ulong)uVar12 >> 0x10) & 0xffffffffff00,1),"","",0,
                             0x10,DAT_100fe54b0,DAT_100fe54b0,0);
        }
        break;
      }
      pHVar5 = pHVar5 + 0x70;
      uVar9 = uVar9 - 1;
    } while (uVar9 != 0);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
