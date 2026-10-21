// ==== LoadFromCreatePacket @ 100132990 ====

/* Player::LoadFromCreatePacket(INetPacket&) */

void __thiscall Player::LoadFromCreatePacket(Player *this,INetPacket *param_1)

{
  Player PVar1;
  void *pvVar2;
  undefined4 uVar3;
  long lVar4;
  uint uVar5;
  int extraout_w10;
  int iVar6;
  ulong uVar7;
  ulong uVar8;
  
  Unit::LoadFromCreatePacket((Unit *)this,param_1);
  uVar7 = *(long *)(param_1 + 0x18) + 2;
  if (*(ulong *)(param_1 + 0x28) < uVar7) {
    uVar5 = 0;
    PVar1 = this[0x1ef];
  }
  else {
    uVar5 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar7;
    PVar1 = this[0x1ef];
  }
  if ((char)PVar1 < '\0') {
    **(undefined1 **)(this + 0x1d8) = 0;
    *(undefined8 *)(this + 0x1e0) = 0;
  }
  else {
    this[0x1d8] = (Player)0x0;
    this[0x1ef] = (Player)0x0;
  }
  lVar4 = *(long *)(param_1 + 0x18);
  uVar7 = *(ulong *)(param_1 + 0x28);
  if ((uVar5 != 0) && (uVar8 = (ulong)uVar5, uVar8 <= uVar7 - lVar4)) {
    if ((char)this[0x1ef] < '\0') {
      **(undefined1 **)(this + 0x1d8) = 0;
      *(undefined8 *)(this + 0x1e0) = 0;
    }
    else {
      this[0x1d8] = (Player)0x0;
      this[0x1ef] = (Player)0x0;
    }
    pvVar2 = operator_new__(uVar8);
    uVar7 = *(long *)(param_1 + 0x18) + uVar8;
    if (uVar7 <= *(ulong *)(param_1 + 0x28)) {
      _memcpy(pvVar2,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar8);
      *(ulong *)(param_1 + 0x18) = uVar7;
    }
    std::string::append((char *)(this + 0x1d8),(ulong)pvVar2);
    operator_delete__(pvVar2);
    lVar4 = *(long *)(param_1 + 0x18);
    uVar7 = *(ulong *)(param_1 + 0x28);
  }
  if (uVar7 < lVar4 + 2U) {
    uVar5 = 0;
    PVar1 = this[0xff];
  }
  else {
    uVar5 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + lVar4);
    *(ulong *)(param_1 + 0x18) = lVar4 + 2U;
    PVar1 = this[0xff];
  }
  if ((char)PVar1 < '\0') {
    **(undefined1 **)(this + 0xe8) = 0;
    *(undefined8 *)(this + 0xf0) = 0;
  }
  else {
    this[0xe8] = (Player)0x0;
    this[0xff] = (Player)0x0;
  }
  lVar4 = *(long *)(param_1 + 0x18);
  uVar7 = *(ulong *)(param_1 + 0x28);
  if ((uVar5 != 0) && (uVar8 = (ulong)uVar5, uVar8 <= uVar7 - lVar4)) {
    if ((char)this[0xff] < '\0') {
      **(undefined1 **)(this + 0xe8) = 0;
      *(undefined8 *)(this + 0xf0) = 0;
    }
    else {
      this[0xe8] = (Player)0x0;
      this[0xff] = (Player)0x0;
    }
    pvVar2 = operator_new__(uVar8);
    uVar7 = *(long *)(param_1 + 0x18) + uVar8;
    if (uVar7 <= *(ulong *)(param_1 + 0x28)) {
      _memcpy(pvVar2,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar8);
      *(ulong *)(param_1 + 0x18) = uVar7;
    }
    std::string::append((char *)(this + 0xe8),(ulong)pvVar2);
    operator_delete__(pvVar2);
    lVar4 = *(long *)(param_1 + 0x18);
    uVar7 = *(ulong *)(param_1 + 0x28);
  }
  if (lVar4 + 4U <= uVar7) {
    *(undefined4 *)(this + 0x100) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar4);
    *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
  }
  LoadFromVipInfoPacket(this,param_1);
  uVar5 = 0x20;
  do {
    Object::SetU32Value((Object *)this,uVar5,param_1);
    uVar5 = uVar5 + 1;
  } while (uVar5 != 0x51);
  (**(code **)(*(long *)this + 0x350))(this,param_1);
  uVar7 = *(long *)(param_1 + 0x18) + 4;
  if (*(ulong *)(param_1 + 0x28) < uVar7) {
    uVar3 = 0;
  }
  else {
    uVar3 = *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar7;
  }
  Unit::SetStandState((Unit *)this,uVar3);
  uVar7 = *(long *)(param_1 + 0x18) + 4;
  iVar6 = extraout_w10;
  if (uVar7 <= *(ulong *)(param_1 + 0x28)) {
    iVar6 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar7;
  }
  this[0x649] = (Player)(iVar6 == *(int *)(*(long *)(this + 0x18) + 0x18));
  return;
}
