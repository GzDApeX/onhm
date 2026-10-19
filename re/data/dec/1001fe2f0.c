// ==== _UpdateName @ 1001fe2f0 ====

/* DlgChatText::_UpdateName(ChatSystem::MessageType, char const*) */

void __thiscall DlgChatText::_UpdateName(DlgChatText *this,uint param_2,long param_3)

{
  ulong uVar1;
  undefined8 ****ppppuVar2;
  undefined4 uVar3;
  int iVar4;
  undefined8 ***local_78;
  undefined8 uStack_70;
  long local_68;
  undefined2 local_60 [12];
  undefined8 ***local_48;
  ulong local_40;
  ulong local_38;
  
  local_48 = (undefined8 ****)0x0;
  local_40 = 0;
  local_38 = 0;
  if (param_3 != 0) {
    std::string::assign((char *)&local_48);
  }
  local_60[0] = 0;
  local_78 = (undefined8 ****)0x0;
  uStack_70 = 0;
  local_68 = 0;
  uVar3 = (&_g_textColor)[param_2];
  if ((int)param_2 < 4) {
    if ((int)param_2 < 2) {
      if (param_2 == 0) {
        iVar4 = 0x1a8;
      }
      else {
        if (param_2 != 1) goto LAB_1001fe4dc;
        iVar4 = 0x1a9;
      }
      goto LAB_1001fe45c;
    }
    if (param_2 != 2) {
      if (param_2 != 3) goto LAB_1001fe4dc;
      iVar4 = 0x1aa;
      goto LAB_1001fe45c;
    }
    CStringManager::GetString(0x1af);
    std::string::assign((char *)&local_78);
    uVar1 = local_40;
    if (-1 < (long)local_38) {
      uVar1 = local_38 >> 0x38;
    }
    if (uVar1 != 0) {
      std::string::append((char *)&local_78);
      CStringManager::GetString(0x52f);
      std::string::append((char *)&local_78);
      std::string::append((char *)&local_78);
      ppppuVar2 = (undefined8 ****)local_48;
      if (-1 < (long)local_38) {
        ppppuVar2 = &local_48;
      }
      std::string::append((char *)&local_78,(ulong)ppppuVar2);
    }
  }
  else {
    if ((int)param_2 < 6) {
      if (param_2 == 4) {
        iVar4 = 0x1ab;
      }
      else {
        if (param_2 != 5) goto LAB_1001fe4dc;
        iVar4 = 0x1ac;
      }
    }
    else if (param_2 == 6) {
      iVar4 = 0x58e;
    }
    else if (param_2 == 7) {
      iVar4 = 0x1ae;
    }
    else {
      if (param_2 != 0xb) goto LAB_1001fe4dc;
      iVar4 = 0x61c;
    }
LAB_1001fe45c:
    CStringManager::GetString(iVar4);
    std::string::assign((char *)&local_78);
  }
  std::string::append((char *)&local_78);
  ppppuVar2 = (undefined8 ****)local_78;
  if (-1 < local_68) {
    ppppuVar2 = &local_78;
  }
  BaseMenu::SetSWFTextLengthProtect
            ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x280),
             ppppuVar2,uVar3,1);
  if (local_68 < 0) {
    operator_delete(local_78);
  }
LAB_1001fe4dc:
  gameswf::as_value::drop_refs((as_value *)local_60);
  if ((long)local_38 < 0) {
    operator_delete(local_48);
  }
  return;
}
