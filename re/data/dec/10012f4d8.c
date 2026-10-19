// ==== DeleteStaticObject @ 10012f4d8 ====

/* ObjectServer::DeleteStaticObject(unsigned long long) */

void __thiscall ObjectServer::DeleteStaticObject(ObjectServer *this,ulonglong param_1)

{
  long lVar1;
  long *plVar2;
  ObjectServer *pOVar3;
  StaticObject *pSVar4;
  
  pOVar3 = *(ObjectServer **)(this + 0x40);
  while( true ) {
    if (pOVar3 == this + 0x38) {
      return;
    }
    pSVar4 = *(StaticObject **)(pOVar3 + 0x10);
    if (*(ulonglong *)(pSVar4 + 8) == param_1) break;
    pOVar3 = *(ObjectServer **)(pOVar3 + 8);
  }
  if (pSVar4[0x648] == (StaticObject)0x1) {
    ObjectMgr::RemoveStaticObject(*(ObjectMgr **)(this + 0x18),pSVar4);
  }
  lVar1 = *(long *)pOVar3;
  plVar2 = *(long **)(pOVar3 + 8);
  *(long **)(lVar1 + 8) = plVar2;
  *plVar2 = lVar1;
  *(long *)(this + 0x48) = *(long *)(this + 0x48) + -1;
  operator_delete(pOVar3);
                    /* WARNING: Could not recover jumptable at 0x00010012f580. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(long *)pSVar4 + 8))(pSVar4);
  return;
}
