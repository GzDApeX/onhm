// ==== Show @ 10037806c ====

/* CPageAuction::Show(bool, bool) */

void __thiscall CPageAuction::Show(CPageAuction *this,bool param_1,bool param_2)

{
  undefined *puVar1;
  long lVar2;
  long lVar3;
  
  if (param_1) {
    if ((*(byte *)(*(long *)(this + 8) + 0x103) & 1) == 0) {
      *(undefined1 *)(*(long *)(this + 0x818) + 0x103) = 0;
      puVar1 = PTR_s_instance_100f7dbe0;
      lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      if (lVar2 != 0) {
        lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)puVar1);
        lVar2 = *(long *)(lVar2 + 0x8900);
        if (lVar2 != 0) {
          lVar3 = 0;
          do {
            BaseBag::SetItemData
                      (*(BaseBag **)(this + 0x3c0),lVar3,*(undefined8 *)(lVar2 + 0x118 + lVar3 * 8),
                       1);
            lVar3 = lVar3 + 1;
          } while (lVar3 != 0x78);
          BaseBag::UpdateItem(*(BaseBag **)(this + 0x3c0));
        }
      }
      if (*(long *)(this + 0x3a8) != 0) {
        *(undefined1 *)(*(long *)(this + 0x3a8) + 0x103) = 0;
        *(undefined8 *)(this + 0x3a8) = 0;
      }
    }
    (**(code **)(*(long *)this + 0x140))(this);
  }
  else if (*(byte *)(*(long *)(this + 8) + 0x103) != 0) {
    if (*(long *)(this + 0x3a8) != 0) {
      *(undefined1 *)(*(long *)(this + 0x3a8) + 0x103) = 0;
      *(undefined8 *)(this + 0x3a8) = 0;
    }
    puVar1 = PTR_s_instance_100f7db78;
    lVar2 = *(long *)PTR_s_instance_100f7db78;
    lVar3 = *(long *)(*(long *)(lVar2 + 0x398) + 8);
    if ((lVar3 != 0) && (*(char *)(lVar3 + 0x103) == '\x01')) {
      DlgGoodsDesc::_Close(SUB81(*(long *)(lVar2 + 0x398),0));
      lVar2 = *(long *)puVar1;
    }
    if (*(DlgMsgBox **)(lVar2 + 0x3d0) != (DlgMsgBox *)0x0) {
      DlgMsgBox::CancelMsg(*(DlgMsgBox **)(lVar2 + 0x3d0),this);
    }
  }
  DlgBase::Show((DlgBase *)this,param_1,param_2);
  return;
}
