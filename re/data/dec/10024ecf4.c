// ==== _InitText @ 10024ecf4 ====

/* DlgLeaderBoard::_InitText() */

void __thiscall DlgLeaderBoard::_InitText(DlgLeaderBoard *this)

{
  undefined *puVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  long lVar4;
  
  puVar1 = PTR_s_instance_100f7db78;
  lVar4 = *(long *)PTR_s_instance_100f7db78;
  uVar3 = *(undefined8 *)(this + 0x2f8);
  uVar2 = CStringManager::GetString(0x747);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x300);
  uVar2 = CStringManager::GetString(0x74c);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x308);
  uVar2 = CStringManager::GetString(0x74d);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x310);
  uVar2 = CStringManager::GetString(0x74e);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x318);
  uVar2 = CStringManager::GetString(0x74f);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 800);
  uVar2 = CStringManager::GetString(0x74a);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x328);
  uVar2 = CStringManager::GetString(0x74b);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x330);
  uVar2 = CStringManager::GetString(0x750);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x348);
  uVar2 = CStringManager::GetString(0x788);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar1 + 8),*(undefined8 *)(this + 0x350),"",0,0,0);
  SetLeftTimeText(this);
  return;
}
