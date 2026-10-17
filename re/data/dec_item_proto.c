// ==== LoadFromItemProto @ 10011c4d8 ====

/* Item::LoadFromItemProto(ItemPrototype&) */

void __thiscall Item::LoadFromItemProto(Item *this,ItemPrototype *param_1)

{
  undefined4 uVar1;
  uint uVar2;
  ulong uVar3;
  Item *pIVar4;
  undefined *puVar5;
  undefined1 auStack_a8 [128];
  long local_28;
  
  local_28 = *(long *)PTR____stack_chk_guard_100f7c500;
  *(undefined8 *)(this + 0xec) = 0;
  *(undefined8 *)(this + 0xe4) = 0;
  *(undefined8 *)(this + 0xdc) = 0;
  *(undefined8 *)(this + 0xd4) = 0;
  *(undefined8 *)(this + 0xcc) = 0;
  *(undefined8 *)(this + 0xc4) = 0;
  CDbStringMgr<String_Item>::GetUtf8String
            (*(undefined4 *)(param_1 + 0xc),auStack_a8,*(undefined4 *)PTR_m_curLang_100f7d560);
  uVar1 = *(undefined4 *)param_1;
  *(undefined4 *)(this + 0x20) = 0;
  *(undefined4 *)(this + 0x24) = uVar1;
  *(undefined8 *)(this + 0x2c) = *(undefined8 *)(param_1 + 4);
  *(undefined4 *)(this + 0x34) = *(undefined4 *)(param_1 + 0x14);
  std::string::assign((char *)(this + 0x38));
  *(undefined4 *)(this + 0x50) = *(undefined4 *)(param_1 + 0xc);
  *(undefined4 *)(this + 0x54) = 0;
  *(undefined4 *)(this + 0x28) = 0;
  *(undefined4 *)(*(long *)(this + 0x18) + 0xc) = 1;
  *(undefined4 *)(*(long *)(this + 0x18) + 0x10) = *(undefined4 *)(param_1 + 0x178);
  *(undefined4 *)(*(long *)(this + 0x18) + 0x18) = *(undefined4 *)(param_1 + 0x14c);
  *(undefined4 *)(*(long *)(this + 0x18) + 0x14) = 0;
  *(undefined4 *)(*(long *)(this + 0x18) + 0x1c) = 0;
  if ((*(int *)(param_1 + 4) == 2) || (*(int *)(param_1 + 4) == 4)) {
    uVar2 = *(uint *)(&DAT_100d0ffd4 + (ulong)*(uint *)(param_1 + 0x2c) * 4);
    *(uint *)(this + 0xa8) = uVar2;
    if (uVar2 != 0) {
      uVar3 = 0;
      pIVar4 = this + 0xac;
      puVar5 = &DAT_100d10040;
      do {
        *(uint *)pIVar4 = ~*(uint *)(param_1 + 0x214) >> (ulong)((uint)uVar3 & 0x1f) & 1;
        *(uint *)(pIVar4 + 0xc) = *(uint *)(puVar5 + (ulong)*(uint *)(param_1 + 0x2c) * 0xc);
        uVar3 = uVar3 + 1;
        pIVar4 = pIVar4 + 4;
        puVar5 = puVar5 + 4;
      } while (uVar2 != uVar3);
    }
  }
  else {
    *(undefined4 *)(this + 0xa8) = 0;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_28) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ==== GetIconName @ 10011c37c ====

/* Item::GetIconName(char*) const */

undefined8 __thiscall Item::GetIconName(Item *this,char *param_1)

{
  int iVar1;
  CTableCache *pCVar2;
  undefined8 uVar3;
  ItemDisplayInfo aIStack_b0 [16];
  void *local_a0;
  char local_89;
  void *local_88;
  char local_71;
  void *local_70;
  long local_68;
  char local_59;
  void *local_58;
  char local_41;
  
  pCVar2 = DatabaseMgr::GetTable<ItemDisplayInfo>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  ItemDisplayInfo::ItemDisplayInfo(aIStack_b0);
  iVar1 = (**(code **)(*(long *)pCVar2 + 0x18))(pCVar2,*(undefined4 *)(this + 0x24),aIStack_b0);
  if (iVar1 == 0) {
LAB_10011c3f8:
    if (*(int *)(this + 0x24) != 0x29d7 && *(int *)(this + 0x24) != 0x29a7) {
      uVar3 = 0;
      *param_1 = '\0';
      goto joined_r0x00010011c484;
    }
  }
  else if (local_59 < '\0') {
    if (local_68 == 0) goto LAB_10011c3f8;
  }
  else if (local_59 == '\0') goto LAB_10011c3f8;
  _sprintf(param_1,"ui/icons/item/%s");
  uVar3 = 1;
joined_r0x00010011c484:
  if (local_41 < '\0') {
    operator_delete(local_58);
  }
  if (local_59 < '\0') {
    operator_delete(local_70);
  }
  if (local_71 < '\0') {
    operator_delete(local_88);
  }
  if (local_89 < '\0') {
    operator_delete(local_a0);
  }
  return uVar3;
}



