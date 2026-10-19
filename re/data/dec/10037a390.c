// ==== Show @ 10037a390 ====

/* CPageAuctionList::Show(bool, bool) */

void __thiscall CPageAuctionList::Show(CPageAuctionList *this,bool param_1,bool param_2)

{
  undefined *puVar1;
  long lVar2;
  
  if (param_1) {
    if ((*(byte *)(*(long *)(this + 8) + 0x103) & 1) == 0) {
      *(undefined4 *)(this + 0x658) = 1;
      if (*(long *)(this + 0x2c0) != 0) {
        *(undefined1 *)(*(long *)(this + 0x2c0) + 0x103) = 0;
        *(undefined8 *)(this + 0x2c0) = 0;
      }
      FUN_10037a4c4(this + 0x348);
      *(undefined1 *)(*(long *)(this + 0x2c8) + 0x103) = 0;
    }
    (**(code **)(*(long *)this + 0x140))(this);
    puVar1 = PTR_s_instance_100f7db78;
    RenderFX::GotoFrame(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),
                        *(character **)(this + 0x268),0,false);
    RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar1 + 0x28),*(character **)(this + 0x278),0,false
                       );
    RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar1 + 0x28),*(character **)(this + 0x288),0,false
                       );
    RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar1 + 0x28),*(character **)(this + 0x298),0,false
                       );
  }
  else if (*(byte *)(*(long *)(this + 8) + 0x103) != 0) {
    if (*(long *)(this + 0x2c0) != 0) {
      *(undefined1 *)(*(long *)(this + 0x2c0) + 0x103) = 0;
      *(undefined8 *)(this + 0x2c0) = 0;
    }
    lVar2 = *(long *)(*(long *)(*(long *)PTR_s_instance_100f7db78 + 0x398) + 8);
    if ((lVar2 != 0) && (*(char *)(lVar2 + 0x103) == '\x01')) {
      DlgGoodsDesc::_Close(SUB81(*(long *)(*(long *)PTR_s_instance_100f7db78 + 0x398),0));
    }
  }
  UpdateButtonCheck(this);
  DlgBase::Show((DlgBase *)this,param_1,param_2);
  return;
}
