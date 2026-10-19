// ==== displayCallback @ 1001c36dc ====

/* DlgAuction::displayCallback(int, int, long) */

void __thiscall DlgAuction::displayCallback(DlgAuction *this,int param_1,int param_2,long param_3)

{
  (**(code **)(**(long **)(this + 600) + 0x70))();
  (**(code **)(**(long **)(this + 0x260) + 0x70))(*(long **)(this + 0x260),param_1,param_2,param_3);
                    /* WARNING: Could not recover jumptable at 0x0001001c374c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(**(long **)(this + 0x268) + 0x70))(*(long **)(this + 0x268),param_1,param_2,param_3);
  return;
}
