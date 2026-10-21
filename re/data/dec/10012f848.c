// ==== SpawnUnit @ 10012f848 ====

/* ObjectServer::SpawnUnit(unsigned long long, INetPacket&) */

Unit * __thiscall ObjectServer::SpawnUnit(ObjectServer *this,ulonglong param_1,INetPacket *param_2)

{
  int iVar1;
  Creature *this_00;
  ObjectServer *pOVar2;
  ObjectServer *pOVar3;
  ObjectServer *pOVar4;
  Unit *pUVar5;
  ObjectServer *pOVar6;
  
  iVar1 = (int)(param_1 >> 0x20);
  if (iVar1 == 0x20a) {
    if (param_1 == *(ulonglong *)(*(long *)PTR_s_instance_100f7dbe0 + 0x88)) {
      this_00 = *(Creature **)(*(long *)PTR_s_instance_100f7da70 + 0x5c0);
    }
    else {
      for (pOVar3 = *(ObjectServer **)(this + 0x28); pOVar3 != (ObjectServer *)0x0;
          pOVar3 = *(ObjectServer **)pOVar3) {
        while (*(ulong *)(pOVar3 + 0x20) <= param_1) {
          if (param_1 <= *(ulong *)(pOVar3 + 0x20)) {
            if ((pOVar3 != this + 0x28) &&
               (pUVar5 = *(Unit **)(pOVar3 + 0x28), pUVar5 != (Unit *)0x0)) {
              (**(code **)(*(long *)pUVar5 + 0x18))(pUVar5,param_2);
              return pUVar5;
            }
            goto LAB_10012f9a4;
          }
          pOVar3 = *(ObjectServer **)(pOVar3 + 8);
          if (pOVar3 == (ObjectServer *)0x0) goto LAB_10012f9a4;
        }
      }
LAB_10012f9a4:
      this_00 = operator_new(0x6f8);
      Player::Player((Player *)this_00,0x20a);
    }
  }
  else {
    if (iVar1 != 0x40a) {
      return (Unit *)0x0;
    }
    for (pOVar3 = *(ObjectServer **)(this + 0x28); pOVar3 != (ObjectServer *)0x0;
        pOVar3 = *(ObjectServer **)pOVar3) {
      while (*(ulong *)(pOVar3 + 0x20) <= param_1) {
        if (param_1 <= *(ulong *)(pOVar3 + 0x20)) {
          if ((pOVar3 != this + 0x28) && (pUVar5 = *(Unit **)(pOVar3 + 0x28), pUVar5 != (Unit *)0x0)
             ) {
            (**(code **)(*(long *)pUVar5 + 0x18))(pUVar5,param_2);
            iVar1 = (**(code **)(*(long *)pUVar5 + 0x240))(pUVar5);
            if (iVar1 == 0) {
              return pUVar5;
            }
            Unit::ApplyAuthoritativeDeadState(pUVar5,false);
            return pUVar5;
          }
          goto LAB_10012f968;
        }
        pOVar3 = *(ObjectServer **)(pOVar3 + 8);
        if (pOVar3 == (ObjectServer *)0x0) goto LAB_10012f968;
      }
    }
LAB_10012f968:
    this_00 = operator_new(0x8b8);
    Creature::Creature(this_00);
  }
  *(ulonglong *)(this_00 + 8) = param_1;
  (**(code **)(*(long *)this_00 + 0x18))(this_00,param_2);
  if (param_1 >> 0x20 == 0x40a) {
    if (*(Unit *)(this_00 + 0xe0) == (Unit)0x1) {
      (**(code **)(*(long *)this_00 + 8))(this_00);
      return (Unit *)0x0;
    }
    (**(code **)(*(long *)this_00 + 0xc0))(this_00);
    iVar1 = (**(code **)(*(long *)this_00 + 0x240))(this_00);
    if (iVar1 != 0) {
      Unit::ApplyAuthoritativeDeadState((Unit *)this_00,false);
    }
  }
  else {
    (**(code **)(*(long *)this_00 + 0xc0))(this_00);
  }
  if (param_1 == *(ulonglong *)(*(ObjectMgr **)PTR_s_instance_100f7dbe0 + 0x88)) {
    ObjectMgr::AddUnit(*(ObjectMgr **)PTR_s_instance_100f7dbe0,(Unit *)this_00);
    Unit::LandOnGround((Unit *)this_00);
  }
  pOVar4 = *(ObjectServer **)(this + 0x28);
  pOVar3 = this + 0x28;
  do {
    pOVar6 = pOVar3;
    if (pOVar4 == (ObjectServer *)0x0) {
LAB_10012fa78:
      pOVar2 = operator_new(0x30);
      *(ulonglong *)(pOVar2 + 0x20) = param_1;
      *(undefined8 *)(pOVar2 + 0x28) = 0;
      *(undefined8 *)pOVar2 = 0;
      *(undefined8 *)(pOVar2 + 8) = 0;
      *(ObjectServer **)(pOVar2 + 0x10) = pOVar3;
      *(ObjectServer **)pOVar6 = pOVar2;
      if (**(long **)(this + 0x20) != 0) {
        *(long *)(this + 0x20) = **(long **)(this + 0x20);
      }
      FUN_10000b484(*(undefined8 *)(this + 0x28),pOVar2);
      *(long *)(this + 0x30) = *(long *)(this + 0x30) + 1;
LAB_10012fac0:
      *(Creature **)(pOVar2 + 0x28) = this_00;
      return (Unit *)this_00;
    }
    while (pOVar2 = pOVar4, pOVar3 = pOVar2, *(ulong *)(pOVar2 + 0x20) <= param_1) {
      if (param_1 <= *(ulong *)(pOVar2 + 0x20)) goto LAB_10012fac0;
      pOVar4 = *(ObjectServer **)(pOVar2 + 8);
      if (*(ObjectServer **)(pOVar2 + 8) == (ObjectServer *)0x0) {
        pOVar6 = pOVar2 + 8;
        goto LAB_10012fa78;
      }
    }
    pOVar4 = *(ObjectServer **)pOVar2;
  } while( true );
}
