// ==== UnpackGuildInfo @ 10002b87c ====

/* CGameSession::UnpackGuildInfo(GuildInformation*, INetPacket&) */

void __thiscall
CGameSession::UnpackGuildInfo(CGameSession *this,GuildInformation *param_1,INetPacket *param_2)

{
  GuildInformation GVar1;
  void *pvVar2;
  uint uVar3;
  long lVar4;
  ulong uVar5;
  long lVar6;
  ulong uVar7;
  GuildInformation *pGVar8;
  long lVar9;
  
  lVar4 = *(long *)(param_2 + 0x18);
  uVar5 = *(ulong *)(param_2 + 0x28);
  if (lVar4 + 4U <= uVar5) {
    *(undefined4 *)param_1 = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar4);
    lVar4 = *(long *)(param_2 + 0x18) + 4;
    *(long *)(param_2 + 0x18) = lVar4;
    uVar5 = *(ulong *)(param_2 + 0x28);
  }
  if (uVar5 < lVar4 + 2U) {
    uVar3 = 0;
    if ((char)param_1[0x1f] < '\0') goto LAB_10002b904;
LAB_10002b8e4:
    param_1[8] = (GuildInformation)0x0;
    param_1[0x1f] = (GuildInformation)0x0;
  }
  else {
    uVar3 = (uint)*(ushort *)(*(long *)(param_2 + 0x10) + lVar4);
    *(ulong *)(param_2 + 0x18) = lVar4 + 2U;
    if (-1 < (char)param_1[0x1f]) goto LAB_10002b8e4;
LAB_10002b904:
    **(undefined1 **)(param_1 + 8) = 0;
    *(undefined8 *)(param_1 + 0x10) = 0;
  }
  lVar4 = *(long *)(param_2 + 0x18);
  uVar5 = *(ulong *)(param_2 + 0x28);
  if ((uVar3 != 0) && (uVar7 = (ulong)uVar3, uVar7 <= uVar5 - lVar4)) {
    if ((char)param_1[0x1f] < '\0') {
      **(undefined1 **)(param_1 + 8) = 0;
      *(undefined8 *)(param_1 + 0x10) = 0;
    }
    else {
      param_1[8] = (GuildInformation)0x0;
      param_1[0x1f] = (GuildInformation)0x0;
    }
    pvVar2 = operator_new__(uVar7);
    uVar5 = *(long *)(param_2 + 0x18) + uVar7;
    if (uVar5 <= *(ulong *)(param_2 + 0x28)) {
      _memcpy(pvVar2,(void *)(*(long *)(param_2 + 0x10) + *(long *)(param_2 + 0x18)),uVar7);
      *(ulong *)(param_2 + 0x18) = uVar5;
    }
    std::string::append((char *)(param_1 + 8),(ulong)pvVar2);
    operator_delete__(pvVar2);
    lVar4 = *(long *)(param_2 + 0x18);
    uVar5 = *(ulong *)(param_2 + 0x28);
  }
  uVar7 = lVar4 + 4;
  if (uVar5 < uVar7) {
    if (uVar7 <= uVar5) goto LAB_10002bbd8;
LAB_10002b9b8:
    if (uVar7 <= uVar5) goto LAB_10002bc00;
LAB_10002b9c0:
    if (uVar7 <= uVar5) goto LAB_10002bc28;
LAB_10002b9c8:
    if (uVar7 <= uVar5) goto LAB_10002bc50;
LAB_10002b9d0:
    if (uVar7 <= uVar5) goto LAB_10002bc78;
LAB_10002b9d8:
    if (uVar7 <= uVar5) goto LAB_10002bca0;
LAB_10002b9e0:
    if (uVar7 <= uVar5) goto LAB_10002bcc8;
LAB_10002b9e8:
    if (uVar7 <= uVar5) goto LAB_10002bcf0;
LAB_10002b9f0:
    if (uVar7 <= uVar5) goto LAB_10002bd18;
LAB_10002b9f8:
    if (uVar5 < uVar7) goto LAB_10002ba18;
  }
  else {
    *(undefined4 *)(param_1 + 0x20) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar4);
    lVar9 = *(long *)(param_2 + 0x18);
    lVar4 = lVar9 + 4;
    *(long *)(param_2 + 0x18) = lVar4;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar7 = lVar9 + 8;
    if (uVar5 < uVar7) goto LAB_10002b9b8;
LAB_10002bbd8:
    *(undefined4 *)(param_1 + 0x24) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar4);
    lVar9 = *(long *)(param_2 + 0x18);
    lVar4 = lVar9 + 4;
    *(long *)(param_2 + 0x18) = lVar4;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar7 = lVar9 + 8;
    if (uVar5 < uVar7) goto LAB_10002b9c0;
LAB_10002bc00:
    *(undefined4 *)(param_1 + 0x28) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar4);
    lVar9 = *(long *)(param_2 + 0x18);
    lVar4 = lVar9 + 4;
    *(long *)(param_2 + 0x18) = lVar4;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar7 = lVar9 + 8;
    if (uVar5 < uVar7) goto LAB_10002b9c8;
LAB_10002bc28:
    *(undefined4 *)(param_1 + 0x2c) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar4);
    lVar9 = *(long *)(param_2 + 0x18);
    lVar4 = lVar9 + 4;
    *(long *)(param_2 + 0x18) = lVar4;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar7 = lVar9 + 8;
    if (uVar5 < uVar7) goto LAB_10002b9d0;
LAB_10002bc50:
    *(undefined4 *)(param_1 + 0x30) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar4);
    lVar9 = *(long *)(param_2 + 0x18);
    lVar4 = lVar9 + 4;
    *(long *)(param_2 + 0x18) = lVar4;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar7 = lVar9 + 8;
    if (uVar5 < uVar7) goto LAB_10002b9d8;
LAB_10002bc78:
    *(undefined4 *)(param_1 + 0x34) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar4);
    lVar9 = *(long *)(param_2 + 0x18);
    lVar4 = lVar9 + 4;
    *(long *)(param_2 + 0x18) = lVar4;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar7 = lVar9 + 8;
    if (uVar5 < uVar7) goto LAB_10002b9e0;
LAB_10002bca0:
    *(undefined4 *)(param_1 + 0x38) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar4);
    lVar9 = *(long *)(param_2 + 0x18);
    lVar4 = lVar9 + 4;
    *(long *)(param_2 + 0x18) = lVar4;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar7 = lVar9 + 8;
    if (uVar5 < uVar7) goto LAB_10002b9e8;
LAB_10002bcc8:
    *(undefined4 *)(param_1 + 0x3c) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar4);
    lVar9 = *(long *)(param_2 + 0x18);
    lVar4 = lVar9 + 4;
    *(long *)(param_2 + 0x18) = lVar4;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar7 = lVar9 + 8;
    if (uVar5 < uVar7) goto LAB_10002b9f0;
LAB_10002bcf0:
    *(undefined4 *)(param_1 + 0x40) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar4);
    lVar9 = *(long *)(param_2 + 0x18);
    lVar4 = lVar9 + 4;
    *(long *)(param_2 + 0x18) = lVar4;
    uVar5 = *(ulong *)(param_2 + 0x28);
    uVar7 = lVar9 + 8;
    if (uVar5 < uVar7) goto LAB_10002b9f8;
LAB_10002bd18:
    *(undefined4 *)(param_1 + 0x44) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar4);
    lVar9 = *(long *)(param_2 + 0x18);
    lVar4 = lVar9 + 4;
    *(long *)(param_2 + 0x18) = lVar4;
    if (*(ulong *)(param_2 + 0x28) < lVar9 + 8U) goto LAB_10002ba18;
  }
  *(undefined4 *)(param_1 + 0x48) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar4);
  lVar4 = *(long *)(param_2 + 0x18) + 4;
  *(long *)(param_2 + 0x18) = lVar4;
LAB_10002ba18:
  pGVar8 = param_1 + 0x50;
  lVar9 = 4;
  do {
    if (*(ulong *)(param_2 + 0x28) < lVar4 + 2U) {
      uVar3 = 0;
      if ((char)pGVar8[0x17] < '\0') goto LAB_10002ba6c;
LAB_10002ba4c:
      *pGVar8 = (GuildInformation)0x0;
      pGVar8[0x17] = (GuildInformation)0x0;
    }
    else {
      uVar3 = (uint)*(ushort *)(*(long *)(param_2 + 0x10) + lVar4);
      *(ulong *)(param_2 + 0x18) = lVar4 + 2U;
      if (-1 < (char)pGVar8[0x17]) goto LAB_10002ba4c;
LAB_10002ba6c:
      **(undefined1 **)pGVar8 = 0;
      *(undefined8 *)(pGVar8 + 8) = 0;
    }
    lVar4 = *(long *)(param_2 + 0x18);
    uVar5 = *(ulong *)(param_2 + 0x28);
    if ((uVar3 != 0) && (uVar7 = (ulong)uVar3, uVar7 <= uVar5 - lVar4)) {
      if ((char)pGVar8[0x17] < '\0') {
        **(undefined1 **)pGVar8 = 0;
        *(undefined8 *)(pGVar8 + 8) = 0;
      }
      else {
        *pGVar8 = (GuildInformation)0x0;
        pGVar8[0x17] = (GuildInformation)0x0;
      }
      pvVar2 = operator_new__(uVar7);
      uVar5 = *(long *)(param_2 + 0x18) + uVar7;
      if (uVar5 <= *(ulong *)(param_2 + 0x28)) {
        _memcpy(pvVar2,(void *)(*(long *)(param_2 + 0x10) + *(long *)(param_2 + 0x18)),uVar7);
        *(ulong *)(param_2 + 0x18) = uVar5;
      }
      std::string::append((char *)pGVar8,(ulong)pvVar2);
      operator_delete__(pvVar2);
      lVar4 = *(long *)(param_2 + 0x18);
      uVar5 = *(ulong *)(param_2 + 0x28);
    }
    uVar7 = lVar4 + 4;
    if (uVar7 <= uVar5) {
      *(undefined4 *)(pGVar8 + 0x18) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar4);
      lVar6 = *(long *)(param_2 + 0x18);
      lVar4 = lVar6 + 4;
      *(long *)(param_2 + 0x18) = lVar4;
      uVar5 = *(ulong *)(param_2 + 0x28);
      uVar7 = lVar6 + 8;
    }
    if (uVar7 <= uVar5) {
      *(undefined4 *)(pGVar8 + 0x1c) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar4);
      lVar4 = *(long *)(param_2 + 0x18) + 4;
      *(long *)(param_2 + 0x18) = lVar4;
    }
    pGVar8 = pGVar8 + 0x20;
    lVar9 = lVar9 + -1;
    if (lVar9 == 0) {
      uVar5 = *(ulong *)(param_2 + 0x28);
      if (lVar4 + 4U <= uVar5) {
        *(undefined4 *)(param_1 + 0xd0) = *(undefined4 *)(*(long *)(param_2 + 0x10) + lVar4);
        lVar4 = *(long *)(param_2 + 0x18) + 4;
        *(long *)(param_2 + 0x18) = lVar4;
        uVar5 = *(ulong *)(param_2 + 0x28);
      }
      if (uVar5 < lVar4 + 2U) {
        uVar3 = 0;
        GVar1 = param_1[0xef];
      }
      else {
        uVar3 = (uint)*(ushort *)(*(long *)(param_2 + 0x10) + lVar4);
        *(ulong *)(param_2 + 0x18) = lVar4 + 2U;
        GVar1 = param_1[0xef];
      }
      if ((char)GVar1 < '\0') {
        **(undefined1 **)(param_1 + 0xd8) = 0;
        *(undefined8 *)(param_1 + 0xe0) = 0;
      }
      else {
        param_1[0xd8] = (GuildInformation)0x0;
        param_1[0xef] = (GuildInformation)0x0;
      }
      if ((uVar3 != 0) &&
         (uVar5 = (ulong)uVar3,
         uVar5 <= (ulong)(*(long *)(param_2 + 0x28) - *(long *)(param_2 + 0x18)))) {
        if ((char)param_1[0xef] < '\0') {
          **(undefined1 **)(param_1 + 0xd8) = 0;
          *(undefined8 *)(param_1 + 0xe0) = 0;
        }
        else {
          param_1[0xd8] = (GuildInformation)0x0;
          param_1[0xef] = (GuildInformation)0x0;
        }
        pvVar2 = operator_new__(uVar5);
        uVar7 = *(long *)(param_2 + 0x18) + uVar5;
        if (uVar7 <= *(ulong *)(param_2 + 0x28)) {
          _memcpy(pvVar2,(void *)(*(long *)(param_2 + 0x10) + *(long *)(param_2 + 0x18)),uVar5);
          *(ulong *)(param_2 + 0x18) = uVar7;
        }
        std::string::append((char *)(param_1 + 0xd8),(ulong)pvVar2);
        operator_delete__(pvVar2);
        return;
      }
      return;
    }
  } while( true );
}
