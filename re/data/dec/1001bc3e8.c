// ==== MsgCallbackTeleportQuestion @ 1001bc3e8 ====

/* DlgAreaMap::MsgCallbackTeleportQuestion(void*, unsigned int) */

void __thiscall DlgAreaMap::MsgCallbackTeleportQuestion(DlgAreaMap *this,void *param_1,uint param_2)

{
  uint uVar1;
  DlgAreaMap *pDVar2;
  uint *puVar3;
  DlgAreaMap *pDVar4;
  undefined8 *puVar5;
  DlgMsgBox *this_00;
  CGameSession *this_01;
  DlgAreaMap *pDVar6;
  DlgAreaMap *pDVar7;
  tag_MsgItem local_128 [23];
  undefined2 local_111;
  undefined8 local_f9;
  undefined8 local_f1;
  undefined8 uStack_e9;
  undefined2 local_e1;
  undefined8 *local_d8;
  undefined1 *local_d0;
  undefined4 local_c8;
  undefined1 local_c4;
  undefined7 local_c0;
  undefined1 uStack_b9;
  undefined1 uStack_b8;
  undefined2 uStack_b7;
  undefined1 local_b0;
  undefined2 local_99;
  undefined2 local_81;
  undefined4 local_7c;
  undefined1 local_78;
  undefined8 local_74;
  undefined4 local_6c;
  undefined4 uStack_68;
  undefined1 local_64;
  
  if ((*(int *)param_1 == 2) && ((__canTeleport & 1) != 0)) {
    this_01 = *(CGameSession **)PTR_s_instance_100f7da70;
    puVar3 = (uint *)ZoneMgr::GetCurDetailZone(*(ZoneMgr **)PTR_s_instance_100f7dbc0,5.0);
    uVar1 = *puVar3;
    pDVar2 = *(DlgAreaMap **)(this + 0x4d8);
    if (*(DlgAreaMap **)(this + 0x4d8) == (DlgAreaMap *)0x0) {
      pDVar6 = this + 0x4d8;
      pDVar7 = this + 0x4d8;
    }
    else {
      do {
        while (pDVar4 = pDVar2, pDVar6 = pDVar4, *(uint *)(pDVar4 + 0x1c) <= uVar1) {
          if (uVar1 <= *(uint *)(pDVar4 + 0x1c)) goto LAB_1001bc4f0;
          pDVar2 = *(DlgAreaMap **)(pDVar4 + 8);
          if (*(DlgAreaMap **)(pDVar4 + 8) == (DlgAreaMap *)0x0) {
            pDVar7 = pDVar4 + 8;
            goto LAB_1001bc494;
          }
        }
        pDVar2 = *(DlgAreaMap **)pDVar4;
        pDVar7 = pDVar4;
      } while (*(DlgAreaMap **)pDVar4 != (DlgAreaMap *)0x0);
    }
LAB_1001bc494:
    pDVar4 = operator_new(0x38);
    *(uint *)(pDVar4 + 0x1c) = uVar1;
    *(undefined8 *)(pDVar4 + 0x20) = 0xffffffff;
    *(undefined8 *)(pDVar4 + 0x28) = 0;
    *(undefined4 *)(pDVar4 + 0x30) = 0xffffffff;
    *(undefined8 *)pDVar4 = 0;
    *(undefined8 *)(pDVar4 + 8) = 0;
    *(DlgAreaMap **)(pDVar4 + 0x10) = pDVar6;
    *(DlgAreaMap **)pDVar7 = pDVar4;
    if (**(long **)(this + 0x4d0) != 0) {
      *(long *)(this + 0x4d0) = **(long **)(this + 0x4d0);
    }
    FUN_10000b484(*(undefined8 *)(this + 0x4d8),pDVar4);
    *(long *)(this + 0x4e0) = *(long *)(this + 0x4e0) + 1;
LAB_1001bc4f0:
    CGameSession::SentBusTeleportConfirmed(this_01,*(uint *)(pDVar4 + 0x20),param_2);
    this_00 = *(DlgMsgBox **)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
    if ((this_00 == (DlgMsgBox *)0x0) || (this[0x588] != (DlgAreaMap)0x1)) {
      Close(this);
    }
    else {
      puVar5 = operator_new(0x28);
      *puVar5 = &PTR_FUN_100e7d520;
      puVar5[1] = ShowMsgToOpenStoreCallback;
      puVar5[2] = 0;
      puVar5[3] = this;
      *(undefined4 *)(puVar5 + 4) = 3;
      local_111 = 0;
      local_128[0] = (tag_MsgItem)0x0;
      local_d8 = (undefined8 *)0x0;
      local_f9 = 0;
      uStack_e9 = 0;
      local_f1 = 0;
      local_e1 = 0;
      local_d0 = &DAT_200000002;
      local_c8 = 0;
      local_c4 = 0;
      local_99 = 0;
      local_b0 = 0;
      local_81 = 0;
      local_7c = 0;
      local_78 = 0;
      local_c0 = 0;
      uStack_b9 = 0;
      uStack_b8 = 0;
      uStack_b7 = 0;
      local_74 = DAT_100d095b0;
      local_6c = DAT_100fe5100;
      uStack_68 = DAT_100fe5100;
      local_64 = 0;
      CStringManager::GetString(0x2094);
      std::string::assign((char *)local_128);
      local_c8 = 0;
      local_d0 = (undefined1 *)DAT_100d0f500;
      local_c4 = 1;
      uStack_b8 = 1;
      local_78 = 0;
      local_d8 = puVar5;
      DlgMsgBox::ShowMsg(this_00,local_128,false);
      this[0x588] = (DlgAreaMap)0x0;
      DlgMsgBox::tag_MsgItem::~tag_MsgItem(local_128);
    }
  }
  *(undefined4 *)param_1 = 0x68;
  return;
}
