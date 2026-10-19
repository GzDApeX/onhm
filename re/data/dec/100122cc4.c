// ==== LoadFromCreatePacket @ 100122cc4 ====

/* LocatableObject::LoadFromCreatePacket(INetPacket&) */

void __thiscall LocatableObject::LoadFromCreatePacket(LocatableObject *this,INetPacket *param_1)

{
  ulong uVar1;
  double dVar2;
  int iVar3;
  ulong uVar4;
  ulong uVar5;
  ulong uVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  undefined4 uVar12;
  double dVar13;
  undefined4 uVar14;
  undefined4 uVar15;
  undefined4 local_5c;
  undefined4 uStack_58;
  undefined4 local_54;
  
  Object::LoadFromCreatePacket((INetPacket *)this);
  uVar5 = *(ulong *)(param_1 + 0x18);
  uVar4 = *(ulong *)(param_1 + 0x28);
  if (uVar5 + 4 <= uVar4) {
    *(undefined4 *)(this + 0x1c4) = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar5);
    uVar5 = *(long *)(param_1 + 0x18) + 4;
    *(ulong *)(param_1 + 0x18) = uVar5;
    uVar4 = *(ulong *)(param_1 + 0x28);
  }
  if (uVar5 + 8 <= uVar4) {
    *(undefined8 *)(this + 0x108) = *(undefined8 *)(*(long *)(param_1 + 0x10) + uVar5);
    uVar5 = *(long *)(param_1 + 0x18) + 8;
    *(ulong *)(param_1 + 0x18) = uVar5;
    uVar4 = *(ulong *)(param_1 + 0x28);
  }
  uVar1 = uVar5 + 4;
  uVar12 = 0;
  if (uVar4 < uVar1) {
    uVar14 = 0;
  }
  else {
    uVar14 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar6 = uVar5 + 8;
    uVar5 = uVar1;
    uVar1 = uVar6;
  }
  uVar6 = uVar1;
  if (uVar1 <= uVar4) {
    uVar12 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar6 = uVar1 + 4;
    uVar5 = uVar1;
  }
  fVar9 = 0.0;
  if (uVar4 < uVar6) {
    uVar15 = 0;
    uVar1 = uVar6;
  }
  else {
    uVar15 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar6;
    uVar1 = uVar6 + 4;
    uVar5 = uVar6;
  }
  uVar6 = uVar1;
  if (uVar1 <= uVar4) {
    fVar9 = *(float *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar6 = uVar1 + 4;
    uVar5 = uVar1;
  }
  fVar11 = 0.0;
  if (uVar4 < uVar6) {
    fVar10 = 0.0;
    uVar1 = uVar6;
  }
  else {
    fVar10 = *(float *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar6;
    uVar1 = uVar6 + 4;
    uVar5 = uVar6;
  }
  if (uVar1 <= uVar4) {
    fVar11 = *(float *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar5 = uVar1;
    uVar1 = uVar1 + 4;
  }
  if (uVar1 <= uVar4) {
    *(undefined4 *)(this + 0xb8) = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar5);
    *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
  }
  local_5c = uVar14;
  uStack_58 = uVar12;
  local_54 = uVar15;
  iVar3 = ProtectedVEC3::operator!=((ProtectedVEC3 *)(this + 0x120),&local_5c);
  if (iVar3 != 0) {
    this[0x1bc] = (LocatableObject)0x1;
  }
  local_5c = uVar14;
  uStack_58 = uVar12;
  local_54 = uVar15;
  ProtectedVEC3::operator=((ProtectedVEC3 *)(this + 0x19c),&local_5c);
  *(undefined8 *)(this + 0x128) = *(undefined8 *)(this + 0x1a4);
  *(undefined8 *)(this + 0x120) = *(undefined8 *)(this + 0x19c);
  *(undefined8 *)(this + 0x130) = *(undefined8 *)(this + 0x1ac);
  dVar2 = DAT_100d091e0;
  fVar8 = fVar10 * fVar10 + fVar9 * fVar9 + fVar11 * fVar11;
  fVar7 = SQRT(fVar8);
  dVar13 = (double)ABS(fVar7);
  if (DAT_100d091e0 <= dVar13) {
    if (((*(float *)(this + 0x154) != fVar9) || (*(float *)(this + 0x158) != fVar10)) ||
       (*(float *)(this + 0x15c) != fVar11)) {
      this[0x1bc] = (LocatableObject)0x1;
    }
    *(float *)(this + 0x16c) = fVar9;
    *(float *)(this + 0x170) = fVar10;
    *(float *)(this + 0x174) = fVar11;
    *(undefined4 *)(this + 0x178) = 0;
    if (fVar8 != 0.0) {
      fVar7 = 1.0 / fVar7;
      *(float *)(this + 0x16c) = fVar9 * fVar7;
      *(float *)(this + 0x170) = fVar10 * fVar7;
      *(float *)(this + 0x174) = fVar11 * fVar7;
    }
  }
  if (**(int **)(this + 0x18) == 0x20a) {
    Player::ResetPlayerMove((Player *)this);
  }
  if (dVar2 <= dVar13) {
    *(float *)(this + 0x154) = fVar9;
    *(float *)(this + 0x158) = fVar10;
    *(float *)(this + 0x15c) = fVar11;
    fVar9 = (float)_atan2f(fVar9,fVar11);
    *(float *)(this + 0x17c) = 3.1415927 - fVar9;
    if (1.0 <= fVar10) {
      uVar12 = 0x3fc90fdb;
    }
    else if (fVar10 <= -1.0) {
      uVar12 = 0xbfc90fdb;
    }
    else {
      uVar12 = _asinf(fVar10);
    }
    *(undefined4 *)(this + 0x180) = uVar12;
  }
  return;
}
