// ==== _InitText @ 10037580c ====

/* CPageAuction::_InitText() */

void __thiscall CPageAuction::_InitText(CPageAuction *this)

{
  undefined *puVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  long lVar4;
  
  puVar1 = PTR_s_instance_100f7db78;
  lVar4 = *(long *)PTR_s_instance_100f7db78;
  uVar3 = *(undefined8 *)(this + 0x268);
  uVar2 = CStringManager::GetString(0x35a);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x270);
  uVar2 = CStringManager::GetString(0x35b);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x298);
  uVar2 = CStringManager::GetString(0x35c);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  uVar2 = CStringManager::GetString(0x360);
  FUN_10020b8e0(this + 0x2d8,uVar2);
  uVar2 = CStringManager::GetString(0x355);
  FUN_10020b8e0(this + 0x340,uVar2);
  return;
}
