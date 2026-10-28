// ==== FUN_100050864 @ 100050864 ====

undefined8 FUN_100050864(undefined8 param_1,undefined8 param_2,undefined8 *param_3,int param_4)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  CTableCache *pCVar4;
  ItemStorage *this;
  long lVar5;
  uint uVar6;
  undefined8 uVar7;
  undefined1 auVar8 [16];
  Item aIStack_14d0 [256];
  uint local_13d0;
  uint local_13cc;
  int local_13c8;
  undefined1 local_13bc;
  int local_12b4;
  void *local_1248;
  char local_1231;
  void *local_1220;
  char local_1209;
  void *local_11e0;
  char local_11c9;
  void *local_11b8;
  char local_11a1;
  void *local_11a0;
  undefined8 local_1160;
  undefined8 uStack_1158;
  undefined8 uStack_1150;
  undefined8 uStack_1148;
  undefined8 local_1140;
  undefined8 uStack_1138;
  undefined8 uStack_1130;
  undefined8 uStack_1128;
  undefined8 local_1120;
  undefined8 uStack_1118;
  undefined8 uStack_1110;
  undefined8 uStack_1108;
  undefined8 local_1100;
  undefined8 uStack_10f8;
  undefined8 uStack_10f0;
  undefined8 uStack_10e8;
  undefined8 local_10e0;
  undefined8 uStack_10d8;
  undefined8 uStack_10d0;
  undefined8 uStack_10c8;
  undefined8 local_10c0;
  undefined8 uStack_10b8;
  undefined8 local_10b0;
  undefined8 uStack_10a8;
  undefined8 local_10a0;
  undefined8 uStack_1098;
  undefined8 local_1090;
  undefined8 uStack_1088;
  undefined8 local_1080;
  undefined8 uStack_1078;
  undefined8 local_1070;
  undefined8 uStack_1068;
  undefined1 auStack_1058 [4096];
  long local_58;
  
  auVar8 = (*(code *)PTR____chkstk_darwin_100f7c490)();
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  ItemPrototype::ItemPrototype((ItemPrototype *)&local_13d0);
  pCVar4 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  iVar2 = (**(code **)(*(long *)pCVar4 + 0x18))(pCVar4,auVar8._8_8_,&local_13d0);
  if (iVar2 != 0) {
    if (((param_4 == 0) || (local_13cc != 10)) || (local_13c8 == 0)) {
LAB_1000509fc:
      *(undefined8 *)((long)param_3 + 6) = 0;
      *param_3 = 0;
      if (*(char *)((long)param_3 + 0x27) < '\0') {
        operator_delete((void *)param_3[2]);
        param_3[2] = 0;
        param_3[3] = 0;
        param_3[4] = 0;
      }
      param_3[2] = 0;
      param_3[3] = 0;
      param_3[4] = 0;
      if (*(char *)((long)param_3 + 0x3f) < '\0') {
        operator_delete((void *)param_3[5]);
        param_3[5] = 0;
        param_3[6] = 0;
        param_3[7] = 0;
      }
      param_3[5] = 0;
      param_3[6] = 0;
      param_3[7] = 0;
      if (*(char *)((long)param_3 + 0x57) < '\0') {
        operator_delete((void *)param_3[8]);
        param_3[8] = 0;
        param_3[9] = 0;
        param_3[10] = 0;
      }
      param_3[8] = 0;
      param_3[9] = 0;
      param_3[10] = 0;
      if (*(char *)((long)param_3 + 0x6f) < '\0') {
        operator_delete((void *)param_3[0xb]);
        param_3[0xb] = 0;
        param_3[0xc] = 0;
        param_3[0xd] = 0;
      }
      param_3[0xb] = 0;
      param_3[0xc] = 0;
      param_3[0xd] = 0;
      *(int *)param_3 = auVar8._8_4_;
      *(int *)((long)param_3 + 4) = auVar8._8_4_;
      *(undefined1 *)((long)param_3 + 9) = local_13bc;
      *(short *)((long)param_3 + 10) = (short)local_13cc;
      *(undefined2 *)((long)param_3 + 0xc) = (undefined2)local_13c8;
      Item::Item(aIStack_14d0);
      Item::LoadFromItemProto(aIStack_14d0,(ItemPrototype *)&local_13d0);
      Item::GetName(aIStack_14d0);
      std::string::assign((char *)(param_3 + 2));
      if (local_13cc < 0xf) {
        std::string::assign((char *)(param_3 + 5));
      }
      _bzero(auStack_1058,0x1000);
      if ((local_12b4 != 0) &&
         (iVar2 = CDbStringMgr<String_Item>::GetUtf8String
                            (local_12b4,auStack_1058,0x1000,*(undefined4 *)PTR_m_curLang_100f7d560),
         iVar2 != 0)) {
        std::string::assign((char *)(param_3 + 8));
      }
      uStack_1068 = 0;
      local_1070 = 0;
      uStack_1078 = 0;
      local_1080 = 0;
      uStack_1088 = 0;
      local_1090 = 0;
      uStack_1098 = 0;
      local_10a0 = 0;
      uStack_10a8 = 0;
      local_10b0 = 0;
      uStack_10b8 = 0;
      local_10c0 = 0;
      uStack_10d8 = 0;
      local_10e0 = 0;
      uStack_10c8 = 0;
      uStack_10d0 = 0;
      uStack_10f8 = 0;
      local_1100 = 0;
      uStack_10e8 = 0;
      uStack_10f0 = 0;
      uStack_1118 = 0;
      local_1120 = 0;
      uStack_1108 = 0;
      uStack_1110 = 0;
      uStack_1138 = 0;
      local_1140 = 0;
      uStack_1128 = 0;
      uStack_1130 = 0;
      uStack_1158 = 0;
      local_1160 = 0;
      uStack_1148 = 0;
      uStack_1150 = 0;
      iVar2 = Item::GetIconName(aIStack_14d0,(char *)&local_1160);
      if (iVar2 != 0) {
        std::string::assign((char *)(param_3 + 0xb));
      }
      Item::~Item(aIStack_14d0);
      uVar7 = 1;
      goto joined_r0x000100050bf8;
    }
    if (((local_13c8 == 4) || (local_13c8 == 2)) &&
       (this = *(ItemStorage **)(auVar8._0_8_ + 0x8900), this != (ItemStorage *)0x0)) {
      uVar3 = ItemStorage::GetItemCount(this,local_13d0,false);
      uVar6 = 0;
      do {
        lVar5 = Hero::GetQuestLogInSlot(auVar8._0_8_,uVar6);
        if ((lVar5 != 0) &&
           (((bVar1 = *(byte *)(lVar5 + 8) & (*(byte *)(lVar5 + 9) ^ 1), (bVar1 & 1) != 0 &&
             ((*(uint *)(lVar5 + 0x238) != 0 && local_13d0 == *(uint *)(lVar5 + 0x238)) &&
              uVar3 <= *(int *)(lVar5 + 0x248) - 1U)) ||
            (((bVar1 & (*(uint *)(lVar5 + 0x23c) != 0 && local_13d0 == *(uint *)(lVar5 + 0x23c))) ==
              1 && uVar3 <= *(int *)(lVar5 + 0x24c) - 1U ||
             (((bVar1 & (*(uint *)(lVar5 + 0x240) != 0 && local_13d0 == *(uint *)(lVar5 + 0x240)))
               == 1 && uVar3 <= *(int *)(lVar5 + 0x250) - 1U ||
              ((bVar1 & (*(uint *)(lVar5 + 0x244) != 0 && local_13d0 == *(uint *)(lVar5 + 0x244)))
               == 1 && uVar3 <= *(int *)(lVar5 + 0x254) - 1U)))))))) goto LAB_1000509fc;
        uVar7 = 0;
        uVar6 = uVar6 + 1;
      } while (uVar6 != 0x14);
      goto joined_r0x000100050bf8;
    }
  }
  uVar7 = 0;
joined_r0x000100050bf8:
  if (local_11a0 != (void *)0x0) {
    operator_delete(local_11a0);
  }
  if (local_11a1 < '\0') {
    operator_delete(local_11b8);
  }
  if (local_11c9 < '\0') {
    operator_delete(local_11e0);
  }
  if (local_1209 < '\0') {
    operator_delete(local_1220);
  }
  if (local_1231 < '\0') {
    operator_delete(local_1248);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return uVar7;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
