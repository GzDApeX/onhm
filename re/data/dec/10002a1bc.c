// ==== HandleBuyChatSticker @ 10002a1bc ====

/* CGameSession::HandleBuyChatSticker(INetPacket&) */

void __thiscall CGameSession::HandleBuyChatSticker(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  undefined *puVar3;
  int iVar4;
  CTableCache *pCVar5;
  char *pcVar6;
  undefined8 uVar7;
  long lVar8;
  ulong uVar9;
  ulong unaff_x19;
  STOREM *pSVar10;
  int unaff_w20;
  long lVar11;
  undefined8 in_stack_fffffffffffffd60;
  undefined8 *puVar12;
  undefined8 local_260;
  undefined4 local_258;
  char acStack_24f [255];
  undefined8 local_150;
  undefined8 uStack_148;
  undefined8 local_140;
  undefined8 uStack_138;
  undefined8 uStack_130;
  undefined8 uStack_128;
  undefined8 local_120;
  undefined8 uStack_118;
  undefined8 uStack_110;
  undefined8 uStack_108;
  undefined8 local_100;
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  undefined8 uStack_e8;
  undefined8 local_e0;
  undefined8 uStack_d8;
  undefined8 uStack_d0;
  undefined8 uStack_c8;
  undefined8 local_c0;
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined8 local_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  undefined8 local_80;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined7 uStack_68;
  undefined1 local_61;
  undefined7 uStack_60;
  undefined8 uStack_59;
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar9 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar9 + 4;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_w20 = *(int *)(*(long *)(param_1 + 0x10) + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar9 + 8;
    uVar9 = uVar1;
    uVar1 = uVar2;
  }
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_x19 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  puVar3 = PTR_s_instance_100f7db78;
  if ((*(long *)PTR_s_instance_100f7db78 == 0) ||
     (lVar11 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x288), lVar11 == 0)) {
    lVar11 = 0;
joined_r0x00010002a388:
    if (unaff_w20 == 1) goto LAB_10002a260;
LAB_10002a38c:
    if ((unaff_w20 == 3) || (unaff_w20 != 2)) {
      SfxUI::Play2DSfx(0x2d,0,0);
      lVar11 = *(long *)puVar3;
      if ((lVar11 != 0) && (lVar11 = *(long *)(lVar11 + 0x3d0), lVar11 != 0)) {
        uVar7 = CStringManager::GetString(0x209e);
        DlgMsgBox::ShowMsg(lVar11,uVar7,0,10,2,1,0,1,
                           CONCAT62((uint6)((ulong)in_stack_fffffffffffffd60 >> 0x10) &
                                    0xffffffffff00,1),"","",0,0x10,DAT_100fdade0,DAT_100fdade0,0);
      }
    }
    else {
      SfxUI::Play2DSfx(0x2d,0,0);
      puVar3 = PTR_s_instance_100f7dba0;
      pSVar10 = *(STOREM **)PTR_s_instance_100f7dba0;
      if (pSVar10 == (STOREM *)0x0) {
        pSVar10 = operator_new(0x6f8);
        STOREM::STOREM(pSVar10);
        (**(code **)(*(long *)pSVar10 + 0x10))(pSVar10,0);
        pSVar10 = *(STOREM **)puVar3;
        if (pSVar10 == (STOREM *)0x0) {
          pSVar10 = operator_new(0x6f8);
          STOREM::STOREM(pSVar10);
          (**(code **)(*(long *)pSVar10 + 0x10))(pSVar10,0);
        }
      }
      if (*(DlgStore **)(pSVar10 + 0x240) != (DlgStore *)0x0) {
        if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
          DlgStore::ShowMsgToOpenStore(*(DlgStore **)(pSVar10 + 0x240),0,2);
          return;
        }
        goto LAB_10002a508;
      }
    }
  }
  else {
    if (*(BuyStickerSlot **)(lVar11 + 0x330) != (BuyStickerSlot *)0x0) {
      BuyStickerSlot::OnBuyStickerResp(*(BuyStickerSlot **)(lVar11 + 0x330));
      lVar11 = *(long *)(lVar11 + 0x328);
      goto joined_r0x00010002a388;
    }
    lVar11 = 0;
    if (unaff_w20 != 1) goto LAB_10002a38c;
LAB_10002a260:
    lVar8 = *(long *)puVar3;
    if (((lVar8 != 0) && (lVar8 = *(long *)(lVar8 + 0x3d0), lVar8 != 0)) &&
       (pCVar5 = DatabaseMgr::GetTable<Sticker_Package>(*(DatabaseMgr **)PTR_s_instance_100f7da60),
       pCVar5 != (CTableCache *)0x0)) {
      local_260 = 0;
      local_258 = 0;
      iVar4 = (**(code **)(*(long *)pCVar5 + 0x18))(pCVar5,unaff_x19,&local_260);
      if (iVar4 != 0) {
        uStack_59 = 0;
        uStack_60 = 0;
        uStack_78 = 0;
        local_80 = 0;
        uStack_68 = 0;
        local_61 = 0;
        uStack_70 = 0;
        uStack_98 = 0;
        local_a0 = 0;
        uStack_88 = 0;
        uStack_90 = 0;
        uStack_b8 = 0;
        local_c0 = 0;
        uStack_a8 = 0;
        uStack_b0 = 0;
        uStack_d8 = 0;
        local_e0 = 0;
        uStack_c8 = 0;
        uStack_d0 = 0;
        uStack_f8 = 0;
        local_100 = 0;
        uStack_e8 = 0;
        uStack_f0 = 0;
        uStack_118 = 0;
        local_120 = 0;
        uStack_108 = 0;
        uStack_110 = 0;
        uStack_138 = 0;
        local_140 = 0;
        uStack_128 = 0;
        uStack_130 = 0;
        uStack_148 = 0;
        local_150 = 0;
        iVar4 = CDbStringMgr<String_Sticker>::GetUtf8String
                          (local_260._4_4_,&local_150,*(undefined4 *)PTR_m_curLang_100f7d638);
        if (iVar4 != 0) {
          pcVar6 = (char *)CStringManager::GetString(0x76e);
          puVar12 = &local_150;
          _snprintf(acStack_24f,0xff,pcVar6);
          DlgMsgBox::ShowMsg(lVar8,acStack_24f,0,10,2,1,0,1,
                             CONCAT62((uint6)((ulong)puVar12 >> 0x10) & 0xffffffffff00,1),"","",0,
                             0x10,DAT_100fdade0,DAT_100fdade0,0);
        }
      }
    }
    if (lVar11 != 0) {
      *(int *)(lVar11 + 0x308) = (int)unaff_x19;
    }
    SfxUI::Play2DSfx(0x2c,0,0);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
LAB_10002a508:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
