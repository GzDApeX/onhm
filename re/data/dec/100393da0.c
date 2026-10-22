// ==== Store @ 100393da0 ====

/* CRandDungeonDlg::Store(std::vector<DunModeSchemeSub, std::allocator<DunModeSchemeSub> >&) */

void __thiscall CRandDungeonDlg::Store(CRandDungeonDlg *this,vector *param_1)

{
  DlgBase *this_00;
  long lVar1;
  
  if (*(long *)PTR_s_instance_100f7db78 == 0) {
    this_00 = (DlgBase *)0x0;
  }
  else {
    this_00 = *(DlgBase **)(*(long *)PTR_s_instance_100f7db78 + 0x358);
  }
  if (*(long *)(this + 0x10) == *(long *)(this + 0x18)) {
    FUN_100393eec();
  }
  *(undefined4 *)(this + 0x28) = *(undefined4 *)(this_00 + 0x120);
  DlgBase::ClearControllerItems(this_00);
  for (lVar1 = *(long *)param_1; lVar1 != *(long *)(param_1 + 8); lVar1 = lVar1 + 0x38) {
    DlgBase::PushControllerItem(this_00,*(character **)(lVar1 + 0x18),true,1);
  }
  return;
}
