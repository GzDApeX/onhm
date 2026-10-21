// ==== UpdateText @ 1001f6f98 ====

/* DlgChatPlayerInfo::UpdateText() */

void __thiscall DlgChatPlayerInfo::UpdateText(DlgChatPlayerInfo *this)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  
  uVar1 = CStringManager::GetString(0x18c);
  uVar2 = CStringManager::GetString(0x5c1);
  uVar3 = CStringManager::GetString(0x18d);
  uVar4 = CStringManager::GetString(0x5c2);
  uVar5 = CStringManager::GetString(0x18e);
  uVar6 = CStringManager::GetString(0x5c3);
  uVar7 = CStringManager::GetString(399);
  uVar8 = CStringManager::GetString(0x5c4);
  *(char **)(this + 0x290) = "";
  *(char **)(this + 0x298) = "";
  *(undefined8 *)(this + 0x2a0) = uVar1;
  *(undefined8 *)(this + 0x2a8) = uVar2;
  *(undefined8 *)(this + 0x2b0) = uVar3;
  *(undefined8 *)(this + 0x2b8) = uVar4;
  *(undefined8 *)(this + 0x2c0) = uVar5;
  *(undefined8 *)(this + 0x2c8) = uVar6;
  *(undefined8 *)(this + 0x2d0) = uVar7;
  *(undefined8 *)(this + 0x2d8) = uVar8;
  return;
}
