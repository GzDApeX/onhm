// ==== Show @ 10037e68c ====

/* CPageBid::Show(bool, bool) */

void __thiscall CPageBid::Show(CPageBid *this,bool param_1,bool param_2)

{
  long lVar1;
  
  if (param_1) {
    if ((*(byte *)(*(long *)(this + 8) + 0x103) & 1) == 0) {
      *(undefined1 *)(*(long *)(this + 0xa80) + 0x103) = 0;
      *(undefined1 *)(*(long *)(this + 0xd50) + 0x103) = 0;
      *(undefined1 *)(*(long *)(this + 0x1020) + 0x103) = 0;
      if (*(long *)(this + 0x358) != 0) {
        *(undefined1 *)(*(long *)(this + 0x358) + 0x103) = 0;
        *(undefined8 *)(this + 0x358) = 0;
      }
    }
    (**(code **)(*(long *)this + 0x140))();
  }
  else if (*(byte *)(*(long *)(this + 8) + 0x103) != 0) {
    if (*(long *)(this + 0x358) != 0) {
      *(undefined1 *)(*(long *)(this + 0x358) + 0x103) = 0;
      *(undefined8 *)(this + 0x358) = 0;
    }
    lVar1 = *(long *)(*(long *)(*(long *)PTR_s_instance_100f7db78 + 0x398) + 8);
    if ((lVar1 != 0) && (*(char *)(lVar1 + 0x103) == '\x01')) {
      DlgGoodsDesc::_Close(SUB81(*(long *)(*(long *)PTR_s_instance_100f7db78 + 0x398),0));
    }
  }
  DlgBase::Show((DlgBase *)this,param_1,param_2);
  return;
}
