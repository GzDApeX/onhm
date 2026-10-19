// ==== DoSplit @ 100378f28 ====

/* CPageAuction::DoSplit(int) */

void __thiscall CPageAuction::DoSplit(CPageAuction *this,int param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  long lVar4;
  CGameSession *this_00;
  ulonglong uVar5;
  ItemStorage *this_01;
  
  this_00 = *(CGameSession **)PTR_s_instance_100f7da70;
  iVar1 = *(int *)(*(long *)(this + 0x888) + 0x20);
  uVar5 = *(ulonglong *)(*(long *)(this + 0x888) + 8);
  lVar4 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  this_01 = *(ItemStorage **)(lVar4 + 0x8900);
  uVar2 = Item::GetSlotTag(*(Item **)(this + 0x888));
  iVar3 = ItemStorage::FindFreeInventorySubSlot(this_01,uVar2);
  CGameSession::SendSplitItem(this_00,iVar1,uVar5,param_1,iVar3);
  return;
}
