// ==== PickItem @ 10025c898 ====

/* DlgLoot::PickItem(int) */

undefined8 __thiscall DlgLoot::PickItem(DlgLoot *this,int param_1)

{
  int iVar1;
  long lVar2;
  
  lVar2 = *(long *)(this + 0x380) + (long)param_1 * 0x108;
  if (*(int *)(*(long *)(lVar2 + 0x18) + 0xc) != 0) {
    DlgItemInfo::SendPickupItemRequest
              (*(DlgItemInfo **)(*(long *)PTR_s_instance_100f7db78 + 800),
               *(ulonglong *)(this + 0xd8),*(int *)(lVar2 + 0x20),*(int *)(lVar2 + 0x100));
    iVar1 = TeachMgr::IsNeedCheckHint();
    if (iVar1 != 0) {
      TeachMgr::CheckHint(*(TeachMgr **)PTR_s_instance_100f7dbd8,0xd,(LocatableObject *)0x0);
    }
  }
  return 1;
}
