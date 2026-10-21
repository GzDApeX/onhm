// ==== _InitText @ 100289830 ====

/* DlgPVPTopList::_InitText() */

void __thiscall DlgPVPTopList::_InitText(DlgPVPTopList *this)

{
  undefined *puVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  long lVar4;
  
  puVar1 = PTR_s_instance_100f7db78;
  lVar4 = *(long *)PTR_s_instance_100f7db78;
  uVar3 = *(undefined8 *)(this + 0x370);
  uVar2 = CStringManager::GetString(0x44f);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x378);
  uVar2 = CStringManager::GetString(0x443);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x390);
  uVar2 = CStringManager::GetString(0x450);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x398);
  uVar2 = CStringManager::GetString(0x451);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x3a0);
  uVar2 = CStringManager::GetString(0x44a);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x3a8);
  uVar2 = CStringManager::GetString(1099);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x3b0);
  uVar2 = CStringManager::GetString(0x44d);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x3b8);
  uVar2 = CStringManager::GetString(0x44e);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x3c0);
  uVar2 = CStringManager::GetString(0x43f);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x3c8);
  uVar2 = CStringManager::GetString(0x456);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  FUN_100289a18(this + 0x278);
  return;
}
