// ==== ResetBid @ 10037f884 ====

/* CPageBid::ResetBid() */

void __thiscall CPageBid::ResetBid(CPageBid *this)

{
  undefined8 uVar1;
  
  if ((char)this[0x7df] < '\0') {
    **(undefined1 **)(this + 0x7c8) = 0;
    *(undefined8 *)(this + 2000) = 0;
  }
  else {
    this[0x7c8] = (CPageBid)0x0;
    this[0x7df] = (CPageBid)0x0;
  }
  *(undefined8 *)(this + 0x7e8) = 0;
  *(undefined8 *)(this + 0x7e0) = 0;
  *(undefined8 *)(this + 0x7f0) = DAT_100d0fd78;
  this[0x7f8] = (CPageBid)0x1;
  _ShowQueryCondition(this);
  *(undefined4 *)(this + 0xad8) = 0;
  *(undefined1 *)(*(long *)(this + 0xa80) + 0x103) = 0;
  if (*(long *)(this + 0xae0) != 0) {
    uVar1 = MenuUI::CBidQualityData::GetData((CBidQualityData *)(this + 0xab8),0);
    (**(code **)(**(long **)(this + 0xae0) + 0x10))(*(long **)(this + 0xae0),uVar1);
  }
  *(undefined4 *)(this + 0xda8) = 0;
  *(undefined1 *)(*(long *)(this + 0xd50) + 0x103) = 0;
  if (*(long *)(this + 0xdb0) != 0) {
    uVar1 = MenuUI::CBidTypeData::GetData((CBidTypeData *)(this + 0xd88),0);
                    /* WARNING: Could not recover jumptable at 0x00010037f948. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(**(long **)(this + 0xdb0) + 0x10))(*(long **)(this + 0xdb0),uVar1);
    return;
  }
  return;
}
