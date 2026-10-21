// ==== sendGetRuneStoneCount @ 100bf8e40 ====

/* CStoreFacade::sendGetRuneStoneCount(void (*)(int)) */

void __thiscall CStoreFacade::sendGetRuneStoneCount(CStoreFacade *this,_func_void_int *param_1)

{
  *(_func_void_int **)(this + 0x18) = param_1;
  GameSessionSendGetRuneStoneCount();
  return;
}
