// ==== Update @ 10012ef8c ====

/* ObjectServer::Update(int) */

void __thiscall ObjectServer::Update(ObjectServer *this,int param_1)

{
  uint uVar1;
  ObjectServer *pOVar2;
  StaticObject *pSVar3;
  EtherealObject *pEVar4;
  ObjectServer *pOVar5;
  bool bVar6;
  long lVar7;
  Unit *pUVar8;
  ObjectMgr *this_00;
  int iVar9;
  code *pcVar10;
  ObjectServer *pOVar11;
  Unit *this_01;
  ObjectServer *pOVar12;
  float fVar13;
  float fVar14;
  float local_88 [2];
  float local_80;
  float afStack_7c [2];
  float local_74;
  
  if (s_enable == '\x01') {
    uVar1 = *(int *)(this + 8) + param_1;
    *(uint *)(this + 8) = uVar1;
    if ((((byte)this[0x10] & 1) != 0) ||
       (*(uint *)(this + 0xc) <= uVar1 || uVar1 + 1000 < *(uint *)(this + 0xc))) {
      lVar7 = SceneMgr::GetTerrainTiled(*(SceneMgr **)(*(long *)PTR_s_instance_100f7db88 + 0x138));
      if ((*(ObjectMgr **)(this + 0x18) != (ObjectMgr *)0x0) &&
         ((lVar7 != 0 && ((*(byte *)(lVar7 + 0x59) & 1) == 0)))) {
        pUVar8 = (Unit *)ObjectMgr::GetHero(*(ObjectMgr **)(this + 0x18));
        if (pUVar8 != (Unit *)0x0) {
          (**(code **)(*(long *)pUVar8 + 0x78))(afStack_7c);
          fVar14 = _MAX_ENTER_RANGE * _MAX_ENTER_RANGE;
          pOVar5 = *(ObjectServer **)(this + 0x20);
joined_r0x00010012f050:
          do {
            if (pOVar5 == this + 0x28) goto LAB_10012f1fc;
            pOVar2 = *(ObjectServer **)(pOVar5 + 8);
            pOVar11 = pOVar5;
            if (*(ObjectServer **)(pOVar5 + 8) == (ObjectServer *)0x0) {
              do {
                pOVar12 = *(ObjectServer **)(pOVar11 + 0x10);
                bVar6 = pOVar11 != *(ObjectServer **)pOVar12;
                pOVar11 = pOVar12;
              } while (bVar6);
            }
            else {
              do {
                pOVar12 = pOVar2;
                pOVar2 = *(ObjectServer **)pOVar12;
              } while (*(ObjectServer **)pOVar12 != (ObjectServer *)0x0);
            }
            this_01 = *(Unit **)(pOVar5 + 0x28);
            pOVar5 = pOVar12;
            if (this_01 != pUVar8) {
              if ((this_01[0xe0] == (Unit)0x1) &&
                 ((*(long *)(this_01 + 0x80) == 0 ||
                  ((*(byte *)(*(long *)(this_01 + 0x80) + 0x132) & 6) == 0)))) {
                DeleteCreature(this,*(ulonglong *)(this_01 + 8));
                goto joined_r0x00010012f050;
              }
              (**(code **)(*(long *)this_01 + 0x78))(local_88,this_01);
              fVar13 = (local_88[0] - afStack_7c[0]) * (local_88[0] - afStack_7c[0]) + 0.0 +
                       (local_80 - local_74) * (local_80 - local_74);
              if (((byte)this_01[0x110] & 1) == 0) {
                iVar9 = **(int **)(this_01 + 0x18);
                this_00 = *(ObjectMgr **)(this + 0x18);
                if (iVar9 == 0x20a) {
                  if (*(float *)(this_00 + 0x118) <= fVar13) goto joined_r0x00010012f050;
                  *(float *)(this_01 + 0x208) = fVar13;
                }
                else if ((*(float *)(this_00 + 0x114) <= fVar13) ||
                        ((*(float *)(this_01 + 0x208) = fVar13, iVar9 == 0x40a &&
                         (((byte)this_01[0x6dd] & 1) == 0)))) {
                  pcVar10 = *(code **)(*(long *)this_01 + 0xf0);
                  iVar9 = param_1;
                  goto LAB_10012f1f4;
                }
                ObjectMgr::AddUnit(this_00,this_01);
                pcVar10 = *(code **)(*(long *)this_01 + 0x98);
                iVar9 = 1;
              }
              else {
                if (fVar14 <= fVar13) {
                  ObjectMgr::RemoveUnit(*(ObjectMgr **)(this + 0x18),this_01);
                  (**(code **)(*(long *)this_01 + 0x98))(this_01,0);
                  if (**(int **)(this_01 + 0x18) == 0x20a) {
                    Player::ResetPlayerMove((Player *)this_01);
                  }
                }
                if ((**(int **)(this_01 + 0x18) != 0x40a) || (((byte)this_01[0x6dd] & 1) != 0))
                goto joined_r0x00010012f050;
                ObjectMgr::RemoveUnit(*(ObjectMgr **)(this + 0x18),this_01);
                pcVar10 = *(code **)(*(long *)this_01 + 0x98);
                iVar9 = 0;
              }
LAB_10012f1f4:
              (*pcVar10)(this_01,iVar9);
            }
          } while( true );
        }
LAB_10012f35c:
        this[0x10] = (ObjectServer)0x0;
        *(uint *)(this + 0xc) = uVar1 + 1000;
      }
    }
  }
  return;
LAB_10012f1fc:
  pOVar5 = *(ObjectServer **)(this + 0x40);
  while (pOVar5 != this + 0x38) {
    pOVar2 = *(ObjectServer **)(pOVar5 + 8);
    pSVar3 = *(StaticObject **)(pOVar5 + 0x10);
    (**(code **)(*(long *)pSVar3 + 0x78))(local_88,pSVar3);
    fVar13 = (local_88[0] - afStack_7c[0]) * (local_88[0] - afStack_7c[0]) + 0.0 +
             (local_80 - local_74) * (local_80 - local_74);
    pOVar5 = pOVar2;
    if (fVar13 <= fVar14) {
      if (((byte)pSVar3[0x648] & 1) == 0) {
        (**(code **)(*(long *)pSVar3 + 0x98))(pSVar3,1);
        ObjectMgr::AddStaticObject(*(ObjectMgr **)(this + 0x18),pSVar3);
      }
    }
    else if ((pSVar3[0x648] != (StaticObject)0x0) && (fVar14 < fVar13)) {
      ObjectMgr::RemoveStaticObject(*(ObjectMgr **)(this + 0x18),pSVar3);
      (**(code **)(*(long *)pSVar3 + 0x98))(pSVar3,0);
    }
  }
  pOVar5 = *(ObjectServer **)(this + 0x58);
joined_r0x00010012f2c0:
  while (pOVar5 != this + 0x50) {
    pOVar2 = *(ObjectServer **)(pOVar5 + 8);
    pEVar4 = *(EtherealObject **)(pOVar5 + 0x10);
    (**(code **)(*(long *)pEVar4 + 0x78))(local_88,pEVar4);
    fVar13 = (local_88[0] - afStack_7c[0]) * (local_88[0] - afStack_7c[0]) + 0.0 +
             (local_80 - local_74) * (local_80 - local_74);
    pOVar5 = pOVar2;
    if (fVar14 < fVar13) goto LAB_10012f34c;
    if (((byte)pEVar4[0x110] & 1) == 0) {
      ObjectMgr::AddEtherealObject(*(ObjectMgr **)(this + 0x18),pEVar4);
      goto LAB_10012f2d8;
    }
  }
  goto LAB_10012f35c;
LAB_10012f34c:
  if ((pEVar4[0x110] != (EtherealObject)0x0) && (fVar14 < fVar13)) {
    ObjectMgr::RemoveEtherealObject(*(ObjectMgr **)(this + 0x18),pEVar4);
LAB_10012f2d8:
    (**(code **)(*(long *)pEVar4 + 0x98))(pEVar4,fVar13 <= fVar14);
  }
  goto joined_r0x00010012f2c0;
}
