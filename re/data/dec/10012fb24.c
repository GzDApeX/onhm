// ==== SpawnStaticObject @ 10012fb24 ====

/* ObjectServer::SpawnStaticObject(unsigned long long, INetPacket&) */

StaticObject * __thiscall
ObjectServer::SpawnStaticObject(ObjectServer *this,ulonglong param_1,INetPacket *param_2)

{
  long *plVar1;
  ObjectServer *pOVar2;
  long lVar3;
  StaticObject *pSVar4;
  
  if (param_1 >> 0x20 == 0x12) {
    for (pOVar2 = *(ObjectServer **)(this + 0x40); pOVar2 != this + 0x38;
        pOVar2 = *(ObjectServer **)(pOVar2 + 8)) {
      pSVar4 = *(StaticObject **)(pOVar2 + 0x10);
      if (*(ulonglong *)(pSVar4 + 8) == param_1) {
        (**(code **)(*(long *)pSVar4 + 0x18))(pSVar4,param_2);
        return pSVar4;
      }
    }
    pSVar4 = operator_new(0x690);
    StaticObject::StaticObject(pSVar4);
    *(ulonglong *)(pSVar4 + 8) = param_1;
    (**(code **)(*(long *)pSVar4 + 0x18))(pSVar4,param_2);
    (**(code **)(*(long *)pSVar4 + 0xc0))(pSVar4);
    (**(code **)(*(long *)pSVar4 + 0x98))(pSVar4,0);
    plVar1 = operator_new(0x18);
    plVar1[1] = (long)(this + 0x38);
    plVar1[2] = (long)pSVar4;
    lVar3 = *(long *)(this + 0x38);
    *plVar1 = lVar3;
    *(long **)(lVar3 + 8) = plVar1;
    *(long **)(this + 0x38) = plVar1;
    *(long *)(this + 0x48) = *(long *)(this + 0x48) + 1;
  }
  else {
    pSVar4 = (StaticObject *)0x0;
  }
  return pSVar4;
}
