// ==== _InitText @ 1003796f8 ====

/* CPageAuctionList::_InitText() */

void __thiscall CPageAuctionList::_InitText(CPageAuctionList *this)

{
  undefined *puVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  long lVar4;
  
  puVar1 = PTR_s_instance_100f7db78;
  lVar4 = *(long *)PTR_s_instance_100f7db78;
  uVar3 = *(undefined8 *)(this + 0x2a0);
  uVar2 = CStringManager::GetString(0x365);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,DAT_100ff07f8,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x2a8);
  uVar2 = CStringManager::GetString(0x366);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,DAT_100ff07f8,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x2b0);
  uVar2 = CStringManager::GetString(0x369);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,DAT_100ff07f8,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x2b8);
  uVar2 = CStringManager::GetString(0x36a);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,DAT_100ff07f8,0,0);
  return;
}
