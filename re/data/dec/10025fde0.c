// ==== Show @ 10025fde0 ====

/* DlgPersonalLoot::Show(bool, bool) */

void __thiscall DlgPersonalLoot::Show(DlgPersonalLoot *this,bool param_1,bool param_2)

{
  uint uVar1;
  DlgBase *pDVar2;
  
  if (*(long *)(this + 8) == 0) {
    return;
  }
  uVar1 = (**(code **)(*(long *)this + 0xa0))();
  if (param_1) {
    if (((uVar1 & 1) == 0) && (*(long *)(*(long *)(this + 0x60) + 0x318) != 0)) {
      DlgItemInfo::HideInfo(SUB81(*(long *)(*(long *)(this + 0x60) + 0x318),0),true);
    }
    DlgBase::Show((DlgBase *)this,true,param_2);
    Layout(this);
    return;
  }
  if (uVar1 != 0) {
    PersonalLoot::DismissView();
  }
  if (this[0x256] == (DlgPersonalLoot)0x1) {
    this[0x256] = (DlgPersonalLoot)0x0;
    pDVar2 = *(DlgBase **)(*(long *)(this + 0x60) + 0x318);
    if (pDVar2 != (DlgBase *)0x0) {
      DlgBase::RemoveDependence((DlgBase *)this,pDVar2);
      DlgItemInfo::HideInfo(SUB81(pDVar2,0),true);
    }
  }
  PersonalLoot::Hide();
  this[0xc34] = (DlgPersonalLoot)0x0;
  this[0xc20] = (DlgPersonalLoot)0x0;
  *(undefined4 *)(this + 0xbb4) = 0;
  *(undefined4 *)(this + 0xc24) = 0;
  DlgBase::Show((DlgBase *)this,false,param_2);
  return;
}
