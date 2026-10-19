// ==== UnpackAuctionInfo @ 10002b1dc ====

/* CGameSession::UnpackAuctionInfo(Auction*, Item*, INetPacket&) */

void __thiscall
CGameSession::UnpackAuctionInfo
          (CGameSession *this,Auction *param_1,Item *param_2,INetPacket *param_3)

{
  Auction AVar1;
  void *pvVar2;
  long lVar3;
  ulong uVar4;
  uint uVar5;
  long lVar6;
  ulong uVar7;
  undefined8 in_x11;
  undefined8 extraout_x11;
  undefined8 extraout_x11_00;
  
  lVar3 = *(long *)(param_3 + 0x18);
  uVar7 = lVar3 + 4;
  uVar4 = *(ulong *)(param_3 + 0x28);
  if (uVar4 < uVar7) {
    if (uVar7 <= uVar4) goto LAB_10002b2d8;
LAB_10002b218:
    if (uVar7 <= uVar4) goto LAB_10002b300;
LAB_10002b220:
    if (uVar7 <= uVar4) goto LAB_10002b328;
LAB_10002b228:
    if (uVar7 <= uVar4) goto LAB_10002b350;
LAB_10002b230:
    if (uVar7 <= uVar4) goto LAB_10002b378;
LAB_10002b238:
    if (uVar7 <= uVar4) goto LAB_10002b3a0;
LAB_10002b240:
    if (uVar7 <= uVar4) goto LAB_10002b3c8;
LAB_10002b248:
    if (uVar7 <= uVar4) goto LAB_10002b3f0;
LAB_10002b250:
    if (uVar7 <= uVar4) goto LAB_10002b418;
LAB_10002b258:
    if (uVar7 <= uVar4) goto LAB_10002b440;
LAB_10002b260:
    if (uVar7 <= uVar4) goto LAB_10002b468;
LAB_10002b268:
    if (uVar4 < uVar7) goto LAB_10002b28c;
  }
  else {
    *(undefined4 *)param_1 = *(undefined4 *)(*(long *)(param_3 + 0x10) + lVar3);
    lVar6 = *(long *)(param_3 + 0x18);
    lVar3 = lVar6 + 4;
    *(long *)(param_3 + 0x18) = lVar3;
    uVar4 = *(ulong *)(param_3 + 0x28);
    uVar7 = lVar6 + 8;
    if (uVar4 < uVar7) goto LAB_10002b218;
LAB_10002b2d8:
    *(undefined4 *)(param_1 + 4) = *(undefined4 *)(*(long *)(param_3 + 0x10) + lVar3);
    lVar6 = *(long *)(param_3 + 0x18);
    lVar3 = lVar6 + 4;
    *(long *)(param_3 + 0x18) = lVar3;
    uVar4 = *(ulong *)(param_3 + 0x28);
    uVar7 = lVar6 + 8;
    if (uVar4 < uVar7) goto LAB_10002b220;
LAB_10002b300:
    *(undefined4 *)(param_1 + 8) = *(undefined4 *)(*(long *)(param_3 + 0x10) + lVar3);
    lVar6 = *(long *)(param_3 + 0x18);
    lVar3 = lVar6 + 4;
    *(long *)(param_3 + 0x18) = lVar3;
    uVar4 = *(ulong *)(param_3 + 0x28);
    uVar7 = lVar6 + 8;
    if (uVar4 < uVar7) goto LAB_10002b228;
LAB_10002b328:
    *(undefined4 *)(param_1 + 0xc) = *(undefined4 *)(*(long *)(param_3 + 0x10) + lVar3);
    lVar6 = *(long *)(param_3 + 0x18);
    lVar3 = lVar6 + 4;
    *(long *)(param_3 + 0x18) = lVar3;
    uVar4 = *(ulong *)(param_3 + 0x28);
    uVar7 = lVar6 + 8;
    if (uVar4 < uVar7) goto LAB_10002b230;
LAB_10002b350:
    *(undefined4 *)(param_1 + 0x10) = *(undefined4 *)(*(long *)(param_3 + 0x10) + lVar3);
    lVar6 = *(long *)(param_3 + 0x18);
    lVar3 = lVar6 + 4;
    *(long *)(param_3 + 0x18) = lVar3;
    uVar4 = *(ulong *)(param_3 + 0x28);
    uVar7 = lVar6 + 8;
    if (uVar4 < uVar7) goto LAB_10002b238;
LAB_10002b378:
    *(undefined4 *)(param_1 + 0x14) = *(undefined4 *)(*(long *)(param_3 + 0x10) + lVar3);
    lVar6 = *(long *)(param_3 + 0x18);
    lVar3 = lVar6 + 4;
    *(long *)(param_3 + 0x18) = lVar3;
    uVar4 = *(ulong *)(param_3 + 0x28);
    uVar7 = lVar6 + 8;
    if (uVar4 < uVar7) goto LAB_10002b240;
LAB_10002b3a0:
    *(undefined4 *)(param_1 + 0x18) = *(undefined4 *)(*(long *)(param_3 + 0x10) + lVar3);
    lVar6 = *(long *)(param_3 + 0x18);
    lVar3 = lVar6 + 4;
    *(long *)(param_3 + 0x18) = lVar3;
    uVar4 = *(ulong *)(param_3 + 0x28);
    uVar7 = lVar6 + 8;
    if (uVar4 < uVar7) goto LAB_10002b248;
LAB_10002b3c8:
    *(undefined4 *)(param_1 + 0x1c) = *(undefined4 *)(*(long *)(param_3 + 0x10) + lVar3);
    lVar6 = *(long *)(param_3 + 0x18);
    lVar3 = lVar6 + 4;
    *(long *)(param_3 + 0x18) = lVar3;
    uVar4 = *(ulong *)(param_3 + 0x28);
    uVar7 = lVar6 + 8;
    if (uVar4 < uVar7) goto LAB_10002b250;
LAB_10002b3f0:
    *(undefined4 *)(param_1 + 0x20) = *(undefined4 *)(*(long *)(param_3 + 0x10) + lVar3);
    lVar6 = *(long *)(param_3 + 0x18);
    lVar3 = lVar6 + 4;
    *(long *)(param_3 + 0x18) = lVar3;
    uVar4 = *(ulong *)(param_3 + 0x28);
    uVar7 = lVar6 + 8;
    if (uVar4 < uVar7) goto LAB_10002b258;
LAB_10002b418:
    *(undefined4 *)(param_1 + 0x24) = *(undefined4 *)(*(long *)(param_3 + 0x10) + lVar3);
    lVar6 = *(long *)(param_3 + 0x18);
    lVar3 = lVar6 + 4;
    *(long *)(param_3 + 0x18) = lVar3;
    uVar4 = *(ulong *)(param_3 + 0x28);
    uVar7 = lVar6 + 8;
    if (uVar4 < uVar7) goto LAB_10002b260;
LAB_10002b440:
    *(undefined4 *)(param_1 + 0x28) = *(undefined4 *)(*(long *)(param_3 + 0x10) + lVar3);
    lVar6 = *(long *)(param_3 + 0x18);
    lVar3 = lVar6 + 4;
    *(long *)(param_3 + 0x18) = lVar3;
    uVar4 = *(ulong *)(param_3 + 0x28);
    uVar7 = lVar6 + 8;
    if (uVar4 < uVar7) goto LAB_10002b268;
LAB_10002b468:
    *(undefined4 *)(param_1 + 0x2c) = *(undefined4 *)(*(long *)(param_3 + 0x10) + lVar3);
    lVar6 = *(long *)(param_3 + 0x18);
    lVar3 = lVar6 + 4;
    *(long *)(param_3 + 0x18) = lVar3;
    uVar4 = *(ulong *)(param_3 + 0x28);
    if (uVar4 < lVar6 + 8U) goto LAB_10002b28c;
  }
  *(undefined4 *)(param_1 + 0x30) = *(undefined4 *)(*(long *)(param_3 + 0x10) + lVar3);
  lVar3 = *(long *)(param_3 + 0x18) + 4;
  *(long *)(param_3 + 0x18) = lVar3;
  uVar4 = *(ulong *)(param_3 + 0x28);
LAB_10002b28c:
  if (uVar4 < lVar3 + 2U) {
    uVar5 = 0;
    AVar1 = param_1[0x4f];
  }
  else {
    uVar5 = (uint)*(ushort *)(*(long *)(param_3 + 0x10) + lVar3);
    *(ulong *)(param_3 + 0x18) = lVar3 + 2U;
    AVar1 = param_1[0x4f];
  }
  if ((char)AVar1 < '\0') {
    **(undefined1 **)(param_1 + 0x38) = 0;
    *(undefined8 *)(param_1 + 0x40) = 0;
  }
  else {
    param_1[0x38] = (Auction)0x0;
    param_1[0x4f] = (Auction)0x0;
  }
  lVar3 = *(long *)(param_3 + 0x18);
  uVar7 = *(ulong *)(param_3 + 0x28);
  if ((uVar5 != 0) && (uVar4 = (ulong)uVar5, uVar4 <= uVar7 - lVar3)) {
    if ((char)param_1[0x4f] < '\0') {
      **(undefined1 **)(param_1 + 0x38) = 0;
      *(undefined8 *)(param_1 + 0x40) = 0;
    }
    else {
      param_1[0x38] = (Auction)0x0;
      param_1[0x4f] = (Auction)0x0;
    }
    pvVar2 = operator_new__(uVar4);
    uVar7 = *(long *)(param_3 + 0x18) + uVar4;
    if (uVar7 <= *(ulong *)(param_3 + 0x28)) {
      _memcpy(pvVar2,(void *)(*(long *)(param_3 + 0x10) + *(long *)(param_3 + 0x18)),uVar4);
      *(ulong *)(param_3 + 0x18) = uVar7;
    }
    std::string::append((char *)(param_1 + 0x38),(ulong)pvVar2);
    operator_delete__(pvVar2);
    lVar3 = *(long *)(param_3 + 0x18);
    uVar7 = *(ulong *)(param_3 + 0x28);
    in_x11 = extraout_x11;
  }
  if (uVar7 < lVar3 + 2U) {
    uVar5 = 0;
    AVar1 = param_1[0x67];
  }
  else {
    uVar5 = (uint)*(ushort *)(*(long *)(param_3 + 0x10) + lVar3);
    *(ulong *)(param_3 + 0x18) = lVar3 + 2U;
    AVar1 = param_1[0x67];
  }
  if ((char)AVar1 < '\0') {
    **(undefined1 **)(param_1 + 0x50) = 0;
    *(undefined8 *)(param_1 + 0x58) = 0;
  }
  else {
    param_1[0x50] = (Auction)0x0;
    param_1[0x67] = (Auction)0x0;
  }
  lVar3 = *(long *)(param_3 + 0x18);
  uVar7 = *(ulong *)(param_3 + 0x28);
  if ((uVar5 != 0) && (uVar4 = (ulong)uVar5, uVar4 <= uVar7 - lVar3)) {
    if ((char)param_1[0x67] < '\0') {
      **(undefined1 **)(param_1 + 0x50) = 0;
      *(undefined8 *)(param_1 + 0x58) = 0;
    }
    else {
      param_1[0x50] = (Auction)0x0;
      param_1[0x67] = (Auction)0x0;
    }
    pvVar2 = operator_new__(uVar4);
    uVar7 = *(long *)(param_3 + 0x18) + uVar4;
    if (uVar7 <= *(ulong *)(param_3 + 0x28)) {
      _memcpy(pvVar2,(void *)(*(long *)(param_3 + 0x10) + *(long *)(param_3 + 0x18)),uVar4);
      *(ulong *)(param_3 + 0x18) = uVar7;
    }
    std::string::append((char *)(param_1 + 0x50),(ulong)pvVar2);
    operator_delete__(pvVar2);
    lVar3 = *(long *)(param_3 + 0x18);
    uVar7 = *(ulong *)(param_3 + 0x28);
    in_x11 = extraout_x11_00;
  }
  if (lVar3 + 4U <= uVar7) {
    *(undefined4 *)(param_1 + 0x68) = *(undefined4 *)(*(long *)(param_3 + 0x10) + lVar3);
    lVar3 = *(long *)(param_3 + 0x18) + 4;
    *(long *)(param_3 + 0x18) = lVar3;
    uVar7 = *(ulong *)(param_3 + 0x28);
  }
  if (lVar3 + 8U <= uVar7) {
    in_x11 = *(undefined8 *)(*(long *)(param_3 + 0x10) + lVar3);
    *(ulong *)(param_3 + 0x18) = lVar3 + 8U;
  }
  *(undefined8 *)(param_2 + 8) = in_x11;
                    /* WARNING: Could not recover jumptable at 0x00010002b684. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(long *)param_2 + 0x18))(param_2,param_3);
  return;
}
