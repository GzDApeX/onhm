// ==== cbHandleVIPPurchase @ 100321488 ====

/* DlgVIPDesc::cbHandleVIPPurchase(void*) */

void __thiscall DlgVIPDesc::cbHandleVIPPurchase(DlgVIPDesc *this,void *param_1)

{
  uint uVar1;
  long lVar2;
  
  if (*(int *)param_1 == 2) {
    uVar1 = *(uint *)(*(long *)(*(long *)PTR_s_instance_100f7db80 + 0x278) + 0x4fc);
    if ((uVar1 < 5) &&
       (lVar2 = *(long *)(*(long *)(*(long *)PTR_s_instance_100f7db80 + 0x278) + (ulong)uVar1 * 8 +
                         0x3b8), lVar2 != 0)) {
      CGameSession::SendSubscribeVIP
                (*(CGameSession **)PTR_s_instance_100f7da70,*(ulonglong *)(lVar2 + 8),
                 *(int *)(this + 600));
    }
                    /* WARNING: Could not recover jumptable at 0x000100321504. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*(long *)this + 0x88))(this,0,1);
    return;
  }
  return;
}
