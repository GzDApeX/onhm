// ==== UnpackGuildMemberInfo @ 10002be1c ====

/* CGameSession::UnpackGuildMemberInfo(GMember_Info_Client*, INetPacket&) */

void __thiscall
CGameSession::UnpackGuildMemberInfo
          (CGameSession *this,GMember_Info_Client *param_1,INetPacket *param_2)

{
  void *pvVar1;
  long lVar2;
  ulong uVar3;
  uint uVar4;
  long lVar5;
  ulong uVar6;
  
  uVar3 = *(long *)(param_2 + 0x18) + 2;
  if (*(ulong *)(param_2 + 0x28) < uVar3) {
    uVar4 = 0;
    if ((char)param_1[0x2f] < '\0') goto LAB_10002be78;
LAB_10002be58:
    param_1[0x18] = (GMember_Info_Client)0x0;
    param_1[0x2f] = (GMember_Info_Client)0x0;
  }
  else {
    uVar4 = (uint)*(ushort *)(*(long *)(param_2 + 0x10) + *(long *)(param_2 + 0x18));
    *(ulong *)(param_2 + 0x18) = uVar3;
    if (-1 < (char)param_1[0x2f]) goto LAB_10002be58;
LAB_10002be78:
    **(undefined1 **)(param_1 + 0x18) = 0;
    *(undefined8 *)(param_1 + 0x20) = 0;
  }
  lVar2 = *(long *)(param_2 + 0x18);
  uVar3 = *(ulong *)(param_2 + 0x28);
  if ((uVar4 != 0) && (uVar6 = (ulong)uVar4, uVar6 <= uVar3 - lVar2)) {
    if ((char)param_1[0x2f] < '\0') {
      **(undefined1 **)(param_1 + 0x18) = 0;
      *(undefined8 *)(param_1 + 0x20) = 0;
    }
    else {
      param_1[0x18] = (GMember_Info_Client)0x0;
      param_1[0x2f] = (GMember_Info_Client)0x0;
    }
    pvVar1 = operator_new__(uVar6);
    uVar3 = *(long *)(param_2 + 0x18) + uVar6;
    if (uVar3 <= *(ulong *)(param_2 + 0x28)) {
      _memcpy(pvVar1,(void *)(*(long *)(param_2 + 0x10) + *(long *)(param_2 + 0x18)),uVar6);
      *(ulong *)(param_2 + 0x18) = uVar3;
    }
    std::string::append((char *)(param_1 + 0x18),(ulong)pvVar1);
    operator_delete__(pvVar1);
    lVar2 = *(long *)(param_2 + 0x18);
    uVar3 = *(ulong *)(param_2 + 0x28);
  }
  if (lVar2 + 4U <= uVar3) {
    *(undefined4 *)(param_1 + 0x30) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar2 = *(long *)(param_2 + 0x18) + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
  }
  if (uVar3 < lVar2 + 2U) {
    uVar4 = 0;
    if ((char)param_1[0x17] < '\0') goto LAB_10002bf78;
LAB_10002bf58:
    *param_1 = (GMember_Info_Client)0x0;
    param_1[0x17] = (GMember_Info_Client)0x0;
  }
  else {
    uVar4 = (uint)*(ushort *)(*(long *)(param_2 + 0x10) + lVar2);
    *(ulong *)(param_2 + 0x18) = lVar2 + 2U;
    if (-1 < (char)param_1[0x17]) goto LAB_10002bf58;
LAB_10002bf78:
    **(undefined1 **)param_1 = 0;
    *(undefined8 *)(param_1 + 8) = 0;
  }
  lVar2 = *(long *)(param_2 + 0x18);
  uVar3 = *(ulong *)(param_2 + 0x28);
  if ((uVar4 != 0) && (uVar6 = (ulong)uVar4, uVar6 <= uVar3 - lVar2)) {
    if ((char)param_1[0x17] < '\0') {
      **(undefined1 **)param_1 = 0;
      *(undefined8 *)(param_1 + 8) = 0;
    }
    else {
      *param_1 = (GMember_Info_Client)0x0;
      param_1[0x17] = (GMember_Info_Client)0x0;
    }
    pvVar1 = operator_new__(uVar6);
    uVar3 = *(long *)(param_2 + 0x18) + uVar6;
    if (uVar3 <= *(ulong *)(param_2 + 0x28)) {
      _memcpy(pvVar1,(void *)(*(long *)(param_2 + 0x10) + *(long *)(param_2 + 0x18)),uVar6);
      *(ulong *)(param_2 + 0x18) = uVar3;
    }
    std::string::append((char *)param_1,(ulong)pvVar1);
    operator_delete__(pvVar1);
    lVar2 = *(long *)(param_2 + 0x18);
    uVar3 = *(ulong *)(param_2 + 0x28);
  }
  if (lVar2 + 1U <= uVar3) {
    param_1[0x35] = *(GMember_Info_Client *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar2 = *(long *)(param_2 + 0x18) + 1;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
  }
  if (lVar2 + 2U <= uVar3) {
    *(undefined2 *)(param_1 + 0x36) = *(undefined2 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar2 = *(long *)(param_2 + 0x18) + 2;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
  }
  uVar6 = lVar2 + 4;
  if (uVar3 < uVar6) {
    if (uVar6 <= uVar3) goto LAB_10002c1c8;
LAB_10002c07c:
    if (uVar3 < uVar6) goto LAB_10002c0a0;
  }
  else {
    *(undefined4 *)(param_1 + 0x48) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 8;
    if (uVar3 < uVar6) goto LAB_10002c07c;
LAB_10002c1c8:
    *(undefined4 *)(param_1 + 0x4c) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    if (uVar3 < lVar5 + 8U) goto LAB_10002c0a0;
  }
  *(undefined4 *)(param_1 + 0x50) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
  lVar2 = *(long *)(param_2 + 0x18) + 4;
  *(long *)(param_2 + 0x18) = lVar2;
  uVar3 = *(ulong *)(param_2 + 0x28);
LAB_10002c0a0:
  if (lVar2 + 1U <= uVar3) {
    param_1[0x34] = *(GMember_Info_Client *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar2 = *(long *)(param_2 + 0x18) + 1;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
  }
  if (lVar2 + 4U <= uVar3) {
    *(undefined4 *)(param_1 + 0x38) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar2 = *(long *)(param_2 + 0x18) + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
  }
  uVar6 = lVar2 + 1;
  if (uVar6 <= uVar3) {
    param_1[0x3c] = *(GMember_Info_Client *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar5 = *(long *)(param_2 + 0x18);
    lVar2 = lVar5 + 1;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
    uVar6 = lVar5 + 2;
  }
  if (uVar6 <= uVar3) {
    param_1[0x3d] = *(GMember_Info_Client *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar2 = *(long *)(param_2 + 0x18) + 1;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
  }
  if (lVar2 + 4U <= uVar3) {
    *(undefined4 *)(param_1 + 0x40) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar2);
    lVar2 = *(long *)(param_2 + 0x18) + 4;
    *(long *)(param_2 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_2 + 0x28);
  }
  if (lVar2 + 1U <= uVar3) {
    param_1[0x44] = *(GMember_Info_Client *)(*(long *)(param_2 + 0x10) + lVar2);
    *(long *)(param_2 + 0x18) = *(long *)(param_2 + 0x18) + 1;
  }
  return;
}
