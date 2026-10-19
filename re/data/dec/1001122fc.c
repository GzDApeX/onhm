// ==== StartAutoInteractive @ 1001122fc ====

/* Hero::StartAutoInteractive(unsigned long long, int) */

void __thiscall Hero::StartAutoInteractive(Hero *this,ulonglong param_1,int param_2)

{
  uint uVar1;
  ulong uVar2;
  LocatableObject *pLVar3;
  long lVar4;
  long *plVar5;
  uint *puVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  
  if (-1 < param_2) {
    RuntimeSample::ObserveDeferred(param_2);
  }
  uVar2 = Unit::IsForceMoving((Unit *)this);
  if ((uVar2 & 1) != 0) {
    return;
  }
  pLVar3 = (LocatableObject *)ObjectMgr::GetObject(*(ObjectMgr **)PTR_s_instance_100f7dbe0,param_1);
  if (pLVar3 == (LocatableObject *)0x0) {
    return;
  }
  *(undefined4 *)(this + 0x7f64) = 0xc47a0000;
  (**(code **)(*(long *)pLVar3 + 0x88))(pLVar3,*(undefined8 *)(this + 0x508));
  fVar7 = (float)(**(code **)(*(long *)this + 0x178))(this);
  fVar7 = fVar7 * 0.66;
  puVar6 = *(uint **)(pLVar3 + 0x18);
  uVar1 = *puVar6;
  if (((uVar1 ^ 0xffffffff) & 0x40a) == 0) {
    fVar8 = (float)puVar6[0x32] * (float)puVar6[0x33];
    if ((float)puVar6[0x32] * (float)puVar6[0x33] <= 0.0) {
      fVar8 = 2.0;
    }
    fVar7 = fVar7 + fVar8;
    if (((((byte)pLVar3[0x633] >> 1 & 1) != 0) && (*(long *)PTR_s_instance_100f7db78 != 0)) &&
       (lVar4 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x360), lVar4 != 0)) {
      *(undefined8 *)(lVar4 + 0xd8) = *(undefined8 *)(pLVar3 + 8);
    }
  }
  else if (((uVar1 ^ 0xffffffff) & 0x20a) == 0) {
    fVar7 = fVar7 + 1.0;
  }
  else if (((uVar1 ^ 0xffffffff) & 0x12) == 0) {
    fVar7 = (float)NEON_ucvtf(*(undefined4 *)(pLVar3 + 0x684));
    fVar7 = fVar7 * 0.01;
  }
  if (*(int *)(this + 0x7f08) == 0) {
    fVar8 = (float)(**(code **)(*(long *)this + 0x60))(this);
    if (DAT_100d0fed8 < (double)fVar8) {
      fVar8 = (float)(**(code **)(*(long *)this + 0x60))(this);
      if ((param_2 < 0) && (DAT_100d091e0 <= (double)fVar8)) goto LAB_1001124d8;
      goto LAB_100112434;
    }
    if (param_2 < 0) {
LAB_1001124d8:
      fVar8 = (float)LocatableObject::GetDistanceFrom((LocatableObject *)this,pLVar3);
      if (fVar7 <= fVar8) {
        return;
      }
      StartInteractive(this,param_1);
      return;
    }
    *(float *)(this + 0x7f18) = fVar7;
  }
  else {
LAB_100112434:
    *(float *)(this + 0x7f18) = fVar7;
    if (param_2 < 0) goto LAB_1001125a4;
  }
  for (plVar5 = *(long **)(*(long *)(this + 0x87b8) + 8); plVar5 != (long *)0x0;
      plVar5 = (long *)*plVar5) {
    while (*(uint *)(plVar5 + 4) <= (uint)param_2) {
      if ((uint)param_2 <= *(uint *)(plVar5 + 4)) {
        if ((plVar5 != (long *)(*(long *)(this + 0x87b8) + 8)) && (lVar4 = plVar5[5], lVar4 != 0)) {
          fVar7 = (float)LocatableObject::GetDistanceFrom((LocatableObject *)this,pLVar3);
          fVar8 = (float)(**(code **)(*(long *)this + 0x178))(this);
          puVar6 = *(uint **)(pLVar3 + 0x18);
          if (((*puVar6 ^ 0xffffffff) & 0x40a) == 0) {
            fVar9 = fVar8 + (float)puVar6[0x33] * (float)puVar6[0x32];
          }
          else {
            fVar9 = fVar8 + 1.0;
            if (((*puVar6 ^ 0xffffffff) & 0x20a) != 0) {
              fVar9 = fVar8;
            }
          }
          fVar8 = *(float *)(lVar4 + 0x80);
          if (*(float *)(lVar4 + 0x80) <= fVar9) {
            fVar8 = fVar9;
          }
          if (fVar8 < fVar7) {
            fVar8 = *(float *)(lVar4 + 0x7c) + (fVar8 - *(float *)(lVar4 + 0x7c)) * 0.66;
          }
          *(float *)(this + 0x7f18) = fVar8;
        }
        goto LAB_1001125a4;
      }
      plVar5 = (long *)plVar5[1];
      if (plVar5 == (long *)0x0) goto LAB_1001125a4;
    }
  }
LAB_1001125a4:
  *(int *)(this + 0x7f08) = 1;
  *(ulonglong *)(this + 0x7f10) = param_1;
  *(int *)(this + 0x7f1c) = param_2;
  return;
}
