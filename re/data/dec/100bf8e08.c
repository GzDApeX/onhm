// ==== setRuneStoneCount @ 100bf8e08 ====

/* CStoreFacade::setRuneStoneCount(int) */

void __thiscall CStoreFacade::setRuneStoneCount(CStoreFacade *this,int param_1)

{
  if (*(code **)(this + 0x18) != (code *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x000100bf8e14. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(this + 0x18))(param_1);
    return;
  }
  return;
}
