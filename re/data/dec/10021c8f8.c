// ==== LoadExtendDataFromPacket @ 10021c8f8 ====

/* DlgFriendList::tag_ItemData::LoadExtendDataFromPacket(INetPacket&) */

void __thiscall
DlgFriendList::tag_ItemData::LoadExtendDataFromPacket(tag_ItemData *this,INetPacket *param_1)

{
  ulong uVar1;
  long lVar2;
  uint uVar3;
  ulong uVar4;
  ulong uVar5;
  ulong uVar6;
  float fVar7;
  float fVar8;
  
  uVar6 = *(ulong *)(param_1 + 0x18);
  uVar4 = uVar6 + 1;
  uVar5 = *(ulong *)(param_1 + 0x28);
  if (uVar5 < uVar4) {
    if (uVar5 < uVar4) goto LAB_10021c924;
LAB_10021c984:
    this[0x43] = *(tag_ItemData *)(*(long *)(param_1 + 0x10) + uVar6);
    lVar2 = *(long *)(param_1 + 0x18);
    uVar6 = lVar2 + 1;
    *(ulong *)(param_1 + 0x18) = uVar6;
    uVar5 = *(ulong *)(param_1 + 0x28);
    if (uVar5 < lVar2 + 2U) goto LAB_10021c948;
  }
  else {
    this[0x42] = *(tag_ItemData *)(*(long *)(param_1 + 0x10) + uVar6);
    lVar2 = *(long *)(param_1 + 0x18);
    uVar6 = lVar2 + 1;
    *(ulong *)(param_1 + 0x18) = uVar6;
    uVar5 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar2 + 2;
    if (uVar4 <= uVar5) goto LAB_10021c984;
LAB_10021c924:
    if (uVar5 < uVar4) goto LAB_10021c948;
  }
  this[0x44] = *(tag_ItemData *)(*(long *)(param_1 + 0x10) + uVar6);
  uVar6 = *(long *)(param_1 + 0x18) + 1;
  *(ulong *)(param_1 + 0x18) = uVar6;
  uVar5 = *(ulong *)(param_1 + 0x28);
LAB_10021c948:
  uVar4 = uVar6 + 2;
  if (uVar5 < uVar4) {
    uVar3 = 0;
    uVar4 = uVar6;
  }
  else {
    uVar3 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar4;
  }
  uVar6 = uVar4 + 4;
  fVar8 = 0.0;
  if (uVar5 < uVar6) {
    fVar7 = 0.0;
  }
  else {
    fVar7 = *(float *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar6;
    uVar1 = uVar4 + 8;
    uVar4 = uVar6;
    uVar6 = uVar1;
  }
  if (uVar6 <= uVar5) {
    fVar8 = *(float *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar6;
    uVar4 = uVar6;
  }
  if (uVar4 + 1 <= uVar5) {
    this[0x45] = *(tag_ItemData *)(*(long *)(param_1 + 0x10) + uVar4);
    *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 1;
  }
  if ((char)this[0x5f] < '\0') {
    **(undefined1 **)(this + 0x48) = 0;
    *(undefined8 *)(this + 0x50) = 0;
  }
  else {
    this[0x48] = (tag_ItemData)0x0;
    this[0x5f] = (tag_ItemData)0x0;
  }
  lVar2 = ZoneMgr::GetCurTopZoneNameFromMap(*(ZoneMgr **)PTR_s_instance_100f7dbc0,uVar3,fVar7,fVar8)
  ;
  if (lVar2 != 0) {
    std::string::assign((char *)(this + 0x48));
    return;
  }
  return;
}
