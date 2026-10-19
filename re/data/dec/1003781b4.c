// ==== PushBagItemByRow @ 1003781b4 ====

/* CPageAuction::PushBagItemByRow(int, int, int) */

void __thiscall
CPageAuction::PushBagItemByRow(CPageAuction *this,int param_1,int param_2,int param_3)

{
  ulong uVar1;
  long lVar2;
  
  if (0 < param_2) {
    uVar1 = (ulong)(uint)param_2;
    lVar2 = (long)(param_3 * param_1) * 0x78 + 0x18;
    do {
      DlgBase::PushControllerItem
                ((DlgBase *)this,*(character **)(*(long *)(*(long *)(this + 0x3c0) + 0x2f0) + lVar2)
                 ,false,1);
      lVar2 = lVar2 + 0x78;
      uVar1 = uVar1 - 1;
    } while (uVar1 != 0);
  }
  return;
}
