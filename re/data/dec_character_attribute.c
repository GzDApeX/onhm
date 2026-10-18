// ==== read @ 10010a1fc ====

/* CharacterAttribute::read(INetPacket&) */

void __thiscall CharacterAttribute::read(CharacterAttribute *this,INetPacket *param_1)

{
  uint uVar1;
  long lVar2;
  ulong uVar3;
  ulong uVar4;
  long lVar5;
  float fVar6;
  
  lVar2 = *(long *)(param_1 + 0x18);
  uVar4 = lVar2 + 4;
  uVar3 = *(ulong *)(param_1 + 0x28);
  if (uVar3 < uVar4) {
    if (uVar4 <= uVar3) goto LAB_10010a544;
LAB_10010a218:
    if (uVar4 <= uVar3) goto LAB_10010a56c;
LAB_10010a220:
    if (uVar4 <= uVar3) goto LAB_10010a594;
LAB_10010a228:
    if (uVar4 <= uVar3) goto LAB_10010a5bc;
LAB_10010a230:
    if (uVar4 <= uVar3) goto LAB_10010a5e4;
LAB_10010a238:
    if (uVar4 <= uVar3) goto LAB_10010a60c;
LAB_10010a240:
    if (uVar4 <= uVar3) goto LAB_10010a634;
LAB_10010a248:
    if (uVar4 <= uVar3) goto LAB_10010a65c;
LAB_10010a250:
    if (uVar4 <= uVar3) goto LAB_10010a684;
LAB_10010a258:
    if (uVar4 <= uVar3) goto LAB_10010a6ac;
LAB_10010a260:
    if (uVar4 <= uVar3) goto LAB_10010a6d4;
LAB_10010a268:
    if (uVar4 <= uVar3) goto LAB_10010a6fc;
LAB_10010a270:
    if (uVar4 <= uVar3) goto LAB_10010a724;
LAB_10010a278:
    if (uVar4 <= uVar3) goto LAB_10010a74c;
LAB_10010a280:
    if (uVar4 <= uVar3) goto LAB_10010a774;
LAB_10010a288:
    if (uVar4 <= uVar3) goto LAB_10010a79c;
LAB_10010a290:
    if (uVar4 <= uVar3) goto LAB_10010a7c4;
LAB_10010a298:
    if (uVar4 <= uVar3) goto LAB_10010a7ec;
LAB_10010a2a0:
    if (uVar4 <= uVar3) goto LAB_10010a814;
LAB_10010a2a8:
    if (uVar4 <= uVar3) goto LAB_10010a83c;
LAB_10010a2b0:
    if (uVar4 <= uVar3) goto LAB_10010a864;
LAB_10010a2b8:
    if (uVar4 <= uVar3) goto LAB_10010a88c;
LAB_10010a2c0:
    if (uVar4 <= uVar3) goto LAB_10010a8b4;
LAB_10010a2c8:
    if (uVar4 <= uVar3) goto LAB_10010a8dc;
LAB_10010a2d0:
    if (uVar4 <= uVar3) goto LAB_10010a904;
LAB_10010a2d8:
    if (uVar4 <= uVar3) goto LAB_10010a2e0;
  }
  else {
    *(undefined4 *)this = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a218;
LAB_10010a544:
    *(undefined4 *)(this + 4) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a220;
LAB_10010a56c:
    *(undefined4 *)(this + 8) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a228;
LAB_10010a594:
    *(undefined4 *)(this + 0xc) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a230;
LAB_10010a5bc:
    *(undefined4 *)(this + 0x10) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a238;
LAB_10010a5e4:
    *(undefined4 *)(this + 0x14) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a240;
LAB_10010a60c:
    *(undefined4 *)(this + 0x18) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a248;
LAB_10010a634:
    *(undefined4 *)(this + 0x1c) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a250;
LAB_10010a65c:
    *(undefined4 *)(this + 0x20) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a258;
LAB_10010a684:
    *(undefined4 *)(this + 0x24) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a260;
LAB_10010a6ac:
    *(undefined4 *)(this + 0x28) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a268;
LAB_10010a6d4:
    *(undefined4 *)(this + 0x2c) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a270;
LAB_10010a6fc:
    *(undefined4 *)(this + 0x30) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a278;
LAB_10010a724:
    *(undefined4 *)(this + 0x34) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a280;
LAB_10010a74c:
    *(undefined4 *)(this + 0x38) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a288;
LAB_10010a774:
    *(undefined4 *)(this + 0x3c) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a290;
LAB_10010a79c:
    *(undefined4 *)(this + 0x40) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a298;
LAB_10010a7c4:
    *(undefined4 *)(this + 0x44) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a2a0;
LAB_10010a7ec:
    *(undefined4 *)(this + 0x48) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a2a8;
LAB_10010a814:
    *(undefined4 *)(this + 0x4c) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a2b0;
LAB_10010a83c:
    *(undefined4 *)(this + 0x50) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a2b8;
LAB_10010a864:
    *(undefined4 *)(this + 0x54) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a2c0;
LAB_10010a88c:
    *(undefined4 *)(this + 0x58) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a2c8;
LAB_10010a8b4:
    *(undefined4 *)(this + 0x5c) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a2d0;
LAB_10010a8dc:
    *(undefined4 *)(this + 0x60) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a2d8;
LAB_10010a904:
    *(undefined4 *)(this + 100) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    if (lVar5 + 8U <= *(ulong *)(param_1 + 0x28)) {
LAB_10010a2e0:
      *(undefined4 *)(this + 0x68) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
      lVar2 = *(long *)(param_1 + 0x18) + 4;
      *(long *)(param_1 + 0x18) = lVar2;
    }
  }
  *(undefined4 *)(this + 0x6c) = 0;
  if (*(uint *)(this + 0x24) == 0) {
    fVar6 = 0.0;
    uVar1 = *(uint *)(this + 0x3c);
  }
  else {
    fVar6 = ((float)(uint)(*(int *)(this + 0x1c) + *(int *)(this + 0x20)) / 2.0) /
            ((float)*(uint *)(this + 0x24) / 1000.0);
    *(float *)(this + 0x6c) = fVar6;
    uVar1 = *(uint *)(this + 0x3c);
  }
  if (uVar1 != 0) {
    *(float *)(this + 0x6c) =
         fVar6 + ((float)(uint)(*(int *)(this + 0x34) + *(int *)(this + 0x38)) / 2.0) /
                 ((float)uVar1 / 1000.0);
  }
  uVar4 = lVar2 + 4;
  uVar3 = *(ulong *)(param_1 + 0x28);
  if (uVar3 < uVar4) {
    if (uVar4 <= uVar3) goto LAB_10010a958;
LAB_10010a370:
    if (uVar4 <= uVar3) goto LAB_10010a980;
LAB_10010a378:
    if (uVar4 <= uVar3) goto LAB_10010a9a8;
LAB_10010a380:
    if (uVar4 <= uVar3) goto LAB_10010a9d0;
LAB_10010a388:
    if (uVar4 <= uVar3) goto LAB_10010a9f8;
LAB_10010a390:
    if (uVar4 <= uVar3) goto LAB_10010aa20;
LAB_10010a398:
    if (uVar4 <= uVar3) goto LAB_10010aa48;
LAB_10010a3a0:
    if (uVar4 <= uVar3) goto LAB_10010aa70;
LAB_10010a3a8:
    if (uVar4 <= uVar3) {
LAB_10010a3b0:
      *(undefined4 *)(this + 0x94) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
      lVar2 = *(long *)(param_1 + 0x18) + 4;
      *(long *)(param_1 + 0x18) = lVar2;
    }
  }
  else {
    *(undefined4 *)(this + 0x70) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a370;
LAB_10010a958:
    *(undefined4 *)(this + 0x74) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a378;
LAB_10010a980:
    *(undefined4 *)(this + 0x78) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a380;
LAB_10010a9a8:
    *(undefined4 *)(this + 0x7c) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a388;
LAB_10010a9d0:
    *(undefined4 *)(this + 0x80) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a390;
LAB_10010a9f8:
    *(undefined4 *)(this + 0x84) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a398;
LAB_10010aa20:
    *(undefined4 *)(this + 0x8c) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a3a0;
LAB_10010aa48:
    *(undefined4 *)(this + 0x88) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a3a8;
LAB_10010aa70:
    *(undefined4 *)(this + 0x90) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    if (lVar5 + 8U <= *(ulong *)(param_1 + 0x28)) goto LAB_10010a3b0;
  }
  *(undefined4 *)(this + 0x98) = 0;
  if (*(uint *)(this + 0x78) != 0) {
    *(float *)(this + 0x98) =
         (((float)(uint)(*(int *)(this + 0x70) + *(int *)(this + 0x74)) / 2.0) * 1000.0) /
         (float)*(uint *)(this + 0x78);
  }
  uVar4 = lVar2 + 4;
  uVar3 = *(ulong *)(param_1 + 0x28);
  if (uVar3 < uVar4) {
    if (uVar4 <= uVar3) goto LAB_10010aac4;
LAB_10010a410:
    if (uVar4 <= uVar3) goto LAB_10010aaec;
LAB_10010a418:
    if (uVar4 <= uVar3) goto LAB_10010ab14;
LAB_10010a420:
    if (uVar4 <= uVar3) goto LAB_10010ab3c;
LAB_10010a428:
    if (uVar4 <= uVar3) goto LAB_10010ab64;
LAB_10010a430:
    if (uVar4 <= uVar3) goto LAB_10010ab8c;
LAB_10010a438:
    if (uVar4 <= uVar3) goto LAB_10010abb4;
LAB_10010a440:
    if (uVar4 <= uVar3) goto LAB_10010abdc;
LAB_10010a448:
    if (uVar4 <= uVar3) goto LAB_10010ac04;
LAB_10010a450:
    if (uVar4 <= uVar3) goto LAB_10010ac2c;
LAB_10010a458:
    if (uVar4 <= uVar3) goto LAB_10010ac54;
LAB_10010a460:
    if (uVar4 <= uVar3) goto LAB_10010ac7c;
LAB_10010a468:
    if (uVar4 <= uVar3) goto LAB_10010aca4;
LAB_10010a470:
    if (uVar4 <= uVar3) goto LAB_10010accc;
LAB_10010a478:
    if (uVar4 <= uVar3) goto LAB_10010acf4;
LAB_10010a480:
    if (uVar4 <= uVar3) goto LAB_10010ad1c;
LAB_10010a488:
    if (uVar4 <= uVar3) goto LAB_10010ad44;
LAB_10010a490:
    if (uVar4 <= uVar3) goto LAB_10010ad6c;
LAB_10010a498:
    if (uVar4 <= uVar3) goto LAB_10010ad94;
LAB_10010a4a0:
    if (uVar4 <= uVar3) goto LAB_10010adbc;
LAB_10010a4a8:
    if (uVar4 <= uVar3) goto LAB_10010ade4;
LAB_10010a4b0:
    if (uVar4 <= uVar3) goto LAB_10010ae0c;
LAB_10010a4b8:
    if (uVar4 <= uVar3) goto LAB_10010ae34;
LAB_10010a4c0:
    if (uVar4 <= uVar3) goto LAB_10010ae5c;
LAB_10010a4c8:
    if (uVar4 <= uVar3) goto LAB_10010ae84;
LAB_10010a4d0:
    if (uVar4 <= uVar3) goto LAB_10010aeac;
LAB_10010a4d8:
    if (uVar4 <= uVar3) goto LAB_10010aed4;
LAB_10010a4e0:
    if (uVar4 <= uVar3) goto LAB_10010aefc;
LAB_10010a4e8:
    if (uVar4 <= uVar3) goto LAB_10010af24;
LAB_10010a4f0:
    if (uVar4 <= uVar3) goto LAB_10010af4c;
LAB_10010a4f8:
    if (uVar4 <= uVar3) goto LAB_10010af74;
LAB_10010a500:
    if (uVar4 <= uVar3) goto LAB_10010af9c;
LAB_10010a508:
    if (uVar4 <= uVar3) {
LAB_10010afc4:
      *(undefined4 *)(this + 0x120) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
      lVar5 = *(long *)(param_1 + 0x18);
      lVar2 = lVar5 + 4;
      *(long *)(param_1 + 0x18) = lVar2;
      if (*(ulong *)(param_1 + 0x28) < lVar5 + 8U) {
        return;
      }
      goto LAB_10010afec;
    }
  }
  else {
    *(undefined4 *)(this + 0x9c) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a410;
LAB_10010aac4:
    *(undefined4 *)(this + 0xa0) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a418;
LAB_10010aaec:
    *(undefined4 *)(this + 0xa4) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a420;
LAB_10010ab14:
    *(undefined4 *)(this + 0xa8) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a428;
LAB_10010ab3c:
    *(undefined4 *)(this + 0xac) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a430;
LAB_10010ab64:
    *(undefined4 *)(this + 0xb0) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a438;
LAB_10010ab8c:
    *(undefined4 *)(this + 0xb4) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a440;
LAB_10010abb4:
    *(undefined4 *)(this + 0xb8) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a448;
LAB_10010abdc:
    *(undefined4 *)(this + 0xbc) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a450;
LAB_10010ac04:
    *(undefined4 *)(this + 0xc0) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a458;
LAB_10010ac2c:
    *(undefined4 *)(this + 0xc4) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a460;
LAB_10010ac54:
    *(undefined4 *)(this + 200) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a468;
LAB_10010ac7c:
    *(undefined4 *)(this + 0xcc) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a470;
LAB_10010aca4:
    *(undefined4 *)(this + 0xd0) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a478;
LAB_10010accc:
    *(undefined4 *)(this + 0xd4) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a480;
LAB_10010acf4:
    *(undefined4 *)(this + 0xd8) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a488;
LAB_10010ad1c:
    *(undefined4 *)(this + 0xdc) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a490;
LAB_10010ad44:
    *(undefined4 *)(this + 0xe0) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a498;
LAB_10010ad6c:
    *(undefined4 *)(this + 0xe4) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a4a0;
LAB_10010ad94:
    *(undefined4 *)(this + 0xe8) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a4a8;
LAB_10010adbc:
    *(undefined4 *)(this + 0xec) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a4b0;
LAB_10010ade4:
    *(undefined4 *)(this + 0xf0) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a4b8;
LAB_10010ae0c:
    *(undefined4 *)(this + 0xf4) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a4c0;
LAB_10010ae34:
    *(undefined4 *)(this + 0xf8) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a4c8;
LAB_10010ae5c:
    *(undefined4 *)(this + 0xfc) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a4d0;
LAB_10010ae84:
    *(undefined4 *)(this + 0x100) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a4d8;
LAB_10010aeac:
    *(undefined4 *)(this + 0x104) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a4e0;
LAB_10010aed4:
    *(undefined4 *)(this + 0x108) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a4e8;
LAB_10010aefc:
    *(undefined4 *)(this + 0x114) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a4f0;
LAB_10010af24:
    *(undefined4 *)(this + 0x10c) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a4f8;
LAB_10010af4c:
    *(undefined4 *)(this + 0x118) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a500;
LAB_10010af74:
    *(undefined4 *)(this + 0x110) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar3 < uVar4) goto LAB_10010a508;
LAB_10010af9c:
    *(undefined4 *)(this + 0x11c) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
    lVar5 = *(long *)(param_1 + 0x18);
    lVar2 = lVar5 + 4;
    *(long *)(param_1 + 0x18) = lVar2;
    uVar3 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 8;
    if (uVar4 <= uVar3) goto LAB_10010afc4;
  }
  if (uVar3 < uVar4) {
    return;
  }
LAB_10010afec:
  *(undefined4 *)(this + 0x124) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar2);
  *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
  return;
}



// ==== LoadFromCharacterStatsPacket @ 10010a1f0 ====

/* Hero::LoadFromCharacterStatsPacket(INetPacket&) */

void __thiscall Hero::LoadFromCharacterStatsPacket(Hero *this,INetPacket *param_1)

{
  CharacterAttribute::read((CharacterAttribute *)(this + 0x8508),param_1);
  return;
}



// ==== SetCurAttr @ 1001a0780 ====

/* ChrBasePage::SetCurAttr(CharacterAttribute&) */

void __thiscall ChrBasePage::SetCurAttr(ChrBasePage *this,CharacterAttribute *param_1)

{
  _memcpy(this + 8,param_1,0x128);
  if (*(long *)(this + 0x228) != 0) {
    tag_Talent::SetTalent
              ((tag_Talent *)(this + 0x238),*(uint *)(this + 0x110),*(uint *)(this + 0x11c));
    tag_Talent::SetTalent
              ((tag_Talent *)(this + 0x278),*(uint *)(this + 0x114),*(uint *)(this + 0x120));
    return;
  }
  return;
}



// ==== SendRequestPlayerAttribute @ 10001d330 ====

/* CGameSession::SendRequestPlayerAttribute(unsigned long long) */

void __thiscall CGameSession::SendRequestPlayerAttribute(CGameSession *this,ulonglong param_1)

{
  undefined **local_170;
  undefined8 local_168;
  ulonglong *local_160;
  undefined8 local_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined2 local_140;
  ulonglong local_13c [32];
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_158 = 0;
  local_140 = 0x98;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_170 = &PTR_FUN_100e709f8;
  local_168 = 0x100;
  uStack_148 = 8;
  local_150 = 8;
  local_160 = local_13c;
  local_13c[0] = param_1;
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_170);
  local_170 = &PTR_FUN_100e709f8;
  if ((local_160 != (ulonglong *)0x0) && (local_160 != local_13c)) {
    operator_delete__(local_160);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ==== HandlePlayerAttributeRespon @ 100020814 ====

/* CGameSession::HandlePlayerAttributeRespon(INetPacket&) */

void __thiscall CGameSession::HandlePlayerAttributeRespon(CGameSession *this,INetPacket *param_1)

{
  undefined *puVar1;
  int iVar2;
  DlgCharacter *this_00;
  
  if (*(Hero **)(this + 0x5c0) != (Hero *)0x0) {
    Hero::LoadFromCharacterStatsPacket(*(Hero **)(this + 0x5c0),param_1);
    puVar1 = PTR_s_instance_100f7db78;
    if (*(DlgCharacter **)(*(long *)PTR_s_instance_100f7db78 + 0x310) != (DlgCharacter *)0x0) {
      DlgCharacter::UpdateCharacterAttributes
                (*(DlgCharacter **)(*(long *)PTR_s_instance_100f7db78 + 0x310));
    }
    IGM::UpdateHeroAccPropValue(*(IGM **)(*(long *)PTR_s_instance_100f7db88 + 0x178));
    if (((*(long *)puVar1 != 0) &&
        (this_00 = *(DlgCharacter **)(*(long *)puVar1 + 0x310), this_00 != (DlgCharacter *)0x0)) &&
       (iVar2 = DlgCharacter::IsPropertyShow(this_00), iVar2 != 0)) {
      DlgCharacter::SetCurAttr(this_00);
      return;
    }
  }
  return;
}



// ==== SetCurAttr @ 1002906cc ====

/* DlgProperty::SetCurAttr() */

void __thiscall DlgProperty::SetCurAttr(DlgProperty *this)

{
  undefined *puVar1;
  undefined8 uVar2;
  long lVar3;
  undefined8 *puVar4;
  CharacterAttribute aCStack_158 [296];
  
  puVar1 = PTR_s_instance_100f7dbe0;
  puVar4 = *(undefined8 **)(this + 600);
  if (puVar4 != (undefined8 *)0x0) {
    uVar2 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    *puVar4 = uVar2;
    lVar3 = ObjectMgr::GetHero(*(ObjectMgr **)puVar1);
    _memcpy(aCStack_158,(void *)(lVar3 + 0x8508),0x128);
    ChrBasePage::SetCurAttr(*(ChrBasePage **)(this + 600),aCStack_158);
  }
  return;
}



// ==== UpdateCharacterAttributes @ 100290670 ====

/* DlgProperty::UpdateCharacterAttributes() */

void __thiscall DlgProperty::UpdateCharacterAttributes(DlgProperty *this)

{
  long lVar1;
  CharacterAttribute aCStack_148 [296];
  
  lVar1 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  _memcpy(aCStack_148,(void *)(lVar1 + 0x8508),0x128);
  if (*(ChrBasePage **)(this + 600) != (ChrBasePage *)0x0) {
    ChrBasePage::SetCurAttr(*(ChrBasePage **)(this + 600),aCStack_148);
  }
  return;
}



// ==== UpdateCharacterAttributes @ 1001ee28c ====

/* DlgCharacter::UpdateCharacterAttributes() */

void __thiscall DlgCharacter::UpdateCharacterAttributes(DlgCharacter *this)

{
  if (*(DlgProperty **)(this + 0x288) != (DlgProperty *)0x0) {
    DlgProperty::UpdateCharacterAttributes(*(DlgProperty **)(this + 0x288));
  }
  if (*(DlgEquipment **)(this + 0x280) != (DlgEquipment *)0x0) {
    DlgEquipment::UpdateEquipPageItems(*(DlgEquipment **)(this + 0x280));
    return;
  }
  return;
}



// ==== UpdateHeroAccPropValue @ 10036299c ====

/* IGM::UpdateHeroAccPropValue() */

void __thiscall IGM::UpdateHeroAccPropValue(IGM *this)

{
  IGM *pIVar1;
  long lVar2;
  Item *this_00;
  long lVar3;
  long lVar4;
  
  pIVar1 = this + 0x6f4;
  *(undefined8 *)(this + 0x7e4) = 0;
  *(undefined8 *)(this + 0x7cc) = 0;
  *(undefined8 *)(this + 0x7c4) = 0;
  *(undefined8 *)(this + 0x7dc) = 0;
  *(undefined8 *)(this + 0x7d4) = 0;
  *(undefined8 *)(this + 0x7ac) = 0;
  *(undefined8 *)(this + 0x7a4) = 0;
  *(undefined8 *)(this + 0x7bc) = 0;
  *(undefined8 *)(this + 0x7b4) = 0;
  *(undefined8 *)(this + 0x78c) = 0;
  *(undefined8 *)(this + 0x784) = 0;
  *(undefined8 *)(this + 0x79c) = 0;
  *(undefined8 *)(this + 0x794) = 0;
  *(undefined8 *)(this + 0x76c) = 0;
  *(undefined8 *)(this + 0x764) = 0;
  *(undefined8 *)(this + 0x77c) = 0;
  *(undefined8 *)(this + 0x774) = 0;
  *(undefined8 *)(this + 0x74c) = 0;
  *(undefined8 *)(this + 0x744) = 0;
  *(undefined8 *)(this + 0x75c) = 0;
  *(undefined8 *)(this + 0x754) = 0;
  *(undefined8 *)(this + 0x72c) = 0;
  *(undefined8 *)(this + 0x724) = 0;
  *(undefined8 *)(this + 0x73c) = 0;
  *(undefined8 *)(this + 0x734) = 0;
  *(undefined8 *)(this + 0x70c) = 0;
  *(undefined8 *)(this + 0x704) = 0;
  *(undefined8 *)(this + 0x71c) = 0;
  *(undefined8 *)(this + 0x714) = 0;
  *(undefined8 *)(this + 0x6fc) = 0;
  *(undefined8 *)pIVar1 = 0;
  lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  lVar4 = 0;
  lVar2 = *(long *)(lVar2 + 0x8900);
  do {
    this_00 = *(Item **)(lVar2 + 0x70 + lVar4);
    if ((this_00 != (Item *)0x0) && (lVar3 = Item::GetProto(this_00), lVar3 != 0)) {
      if (0 < *(int *)(lVar3 + 0x74)) {
        *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0x70) * 4) =
             *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0x70) * 4) + *(int *)(lVar3 + 0x74);
      }
      if (0 < *(int *)(lVar3 + 0x7c)) {
        *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0x78) * 4) =
             *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0x78) * 4) + *(int *)(lVar3 + 0x7c);
      }
      if (0 < *(int *)(lVar3 + 0x84)) {
        *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0x80) * 4) =
             *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0x80) * 4) + *(int *)(lVar3 + 0x84);
      }
      if (0 < *(int *)(lVar3 + 0x8c)) {
        *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0x88) * 4) =
             *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0x88) * 4) + *(int *)(lVar3 + 0x8c);
      }
      if (0 < *(int *)(lVar3 + 0x94)) {
        *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0x90) * 4) =
             *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0x90) * 4) + *(int *)(lVar3 + 0x94);
      }
      if (0 < *(int *)(lVar3 + 0x9c)) {
        *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0x98) * 4) =
             *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0x98) * 4) + *(int *)(lVar3 + 0x9c);
      }
      if (0 < *(int *)(lVar3 + 0xa4)) {
        *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0xa0) * 4) =
             *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0xa0) * 4) + *(int *)(lVar3 + 0xa4);
      }
      if (0 < *(int *)(lVar3 + 0xac)) {
        *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0xa8) * 4) =
             *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0xa8) * 4) + *(int *)(lVar3 + 0xac);
      }
      if (0 < *(int *)(lVar3 + 0xb4)) {
        *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0xb0) * 4) =
             *(int *)(pIVar1 + (ulong)*(uint *)(lVar3 + 0xb0) * 4) + *(int *)(lVar3 + 0xb4);
      }
    }
    lVar4 = lVar4 + 8;
  } while (lVar4 != 0xa0);
  return;
}



// ==== SetSWFAccPropText @ 10036265c ====

/* IGM::SetSWFAccPropText(gameswf::character*, unsigned int, bool, char const*) */

void __thiscall
IGM::SetSWFAccPropText(IGM *this,character *param_1,uint param_2,bool param_3,char *param_4)

{
  undefined4 *puVar1;
  char acStack_248 [256];
  char acStack_148 [256];
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  CStringManager::FormatNumber(param_2 & 0x7fffffff,acStack_248,0x100);
  if (param_4 == (char *)0x0) {
    _strcpy(acStack_148,acStack_248);
  }
  else {
    _sprintf(acStack_148,param_4);
  }
  puVar1 = &DAT_100ff0004;
  if (-1 < (int)param_2 || !param_3) {
    puVar1 = &DAT_100feffd0;
  }
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),param_1,acStack_148,*puVar1,0,0);
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ==== SetCurAttr @ 100324ea4 ====

/* DlgWatProperty::SetCurAttr(CharacterAttribute&) */

void __thiscall DlgWatProperty::SetCurAttr(DlgWatProperty *this,CharacterAttribute *param_1)

{
  ChrBasePage::SetCurAttr(*(ChrBasePage **)(this + 600),param_1);
  return;
}



// ==== SetTalent @ 1001a07d8 ====

/* tag_Talent::SetTalent(unsigned int, unsigned int) */

void __thiscall tag_Talent::SetTalent(tag_Talent *this,uint param_1,uint param_2)

{
  int iVar1;
  CTableCache *pCVar2;
  undefined8 in_x6;
  undefined8 in_x7;
  ulong uVar3;
  undefined8 local_f0;
  void *pvStack_e8;
  undefined8 local_e0;
  long lStack_d8;
  void *local_d0;
  undefined8 uStack_c8;
  long local_c0;
  undefined8 local_b0;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined8 uStack_98;
  undefined8 local_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  undefined8 uStack_78;
  undefined8 local_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined8 uStack_58;
  undefined8 local_50;
  undefined8 uStack_48;
  undefined8 uStack_40;
  undefined8 uStack_38;
  long local_28;
  
  local_28 = *(long *)PTR____stack_chk_guard_100f7c500;
  *(uint *)(this + 0x18) = param_1;
  *(uint *)(this + 0x38) = param_2;
  local_c0 = 0;
  lStack_d8 = 0;
  local_e0 = 0;
  uStack_c8 = 0;
  local_d0 = (void *)0x0;
  pvStack_e8 = (void *)0x0;
  local_f0 = 0;
  std::string::assign((char *)((ulong)&local_f0 | 8));
  pCVar2 = DatabaseMgr::GetTable<Spell_Skillset>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  iVar1 = (**(code **)(*(long *)pCVar2 + 0x18))(pCVar2,*(undefined4 *)(this + 0x18),&local_f0);
  if (iVar1 != 0) {
    std::string::operator=((string *)(this + 0x20),(string *)((ulong)&local_f0 | 8));
  }
  uStack_48 = 0;
  local_50 = 0;
  uStack_38 = 0;
  uStack_40 = 0;
  uStack_68 = 0;
  local_70 = 0;
  uStack_58 = 0;
  uStack_60 = 0;
  uStack_88 = 0;
  local_90 = 0;
  uStack_78 = 0;
  uStack_80 = 0;
  uStack_a8 = 0;
  local_b0 = 0;
  uStack_98 = 0;
  uStack_a0 = 0;
  uVar3 = (ulong)*(uint *)(this + 0x38);
  _snprintf((char *)&local_b0,0x80,"%d");
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),*(undefined8 *)(this + 0x10),
             &local_b0,0,0,0,in_x6,in_x7,uVar3);
  if (local_c0 < 0) {
    operator_delete(local_d0);
  }
  if (lStack_d8 < 0) {
    operator_delete(pvStack_e8);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_28) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ==== _InitText @ 1001a33b8 ====

/* ChrMeleePage::_InitText() */

void __thiscall ChrMeleePage::_InitText(ChrMeleePage *this)

{
  undefined8 uVar1;
  undefined8 uVar2;
  long lVar3;
  
  lVar3 = *(long *)PTR_s_instance_100f7db78;
  uVar2 = *(undefined8 *)this;
  uVar1 = CStringManager::GetString(0x161);
  BaseMenu::SetSWFText((BaseMenu *)(lVar3 + 8),uVar2,uVar1,0,0,0);
  return;
}



// ==== UpdateProperty @ 1001a3400 ====

/* ChrMeleePage::UpdateProperty() */

void __thiscall ChrMeleePage::UpdateProperty(ChrMeleePage *this)

{
  char *pcVar1;
  char *pcVar2;
  undefined2 *puVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  undefined *puVar7;
  int iVar8;
  long lVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  long *plVar12;
  float fVar13;
  float fVar14;
  tu_string local_320;
  undefined1 uStack_31f;
  undefined6 uStack_31e;
  int local_318;
  undefined7 local_310;
  char cStack_309;
  uint local_308;
  undefined2 local_300 [12];
  char acStack_2e8 [128];
  char acStack_268 [128];
  char acStack_1e8 [128];
  char local_168 [256];
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_300[0] = 0;
  lVar9 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  iVar8 = CStringManager::m_nLanguage;
  CStringManager::FormatNumber(*(float *)(lVar9 + 0x8574),acStack_2e8,0x80,0x80,2);
  if (iVar8 == 0xb) {
    uVar10 = CStringManager::GetString(0x175);
    FUN_1001a0318(&local_320,uVar10,acStack_2e8);
    _snprintf(local_168,0x100,"%s");
    if (cStack_309 < '\0') {
      operator_delete((void *)CONCAT62(uStack_31e,CONCAT11(uStack_31f,local_320)));
    }
  }
  else {
    CStringManager::GetString(0x175);
    _sprintf(local_168,"%s %s");
  }
  puVar7 = PTR_s_instance_100f7db78;
  IGM::SetSWFAccPropText
            (*(IGM **)PTR_s_instance_100f7db78,*(character **)(this + 8),local_168,false);
  iVar4 = *(int *)(lVar9 + 0x8524);
  iVar5 = *(int *)(lVar9 + 0x8528);
  CStringManager::FormatNumber(iVar4,acStack_1e8,0x80);
  CStringManager::FormatNumber(iVar5,acStack_268,0x80);
  fVar13 = (float)NEON_ucvtf(*(undefined4 *)(lVar9 + 0x852c));
  CStringManager::FormatNumber(fVar13 / 1000.0,acStack_2e8,0x80,0x80,2);
  if (iVar8 == 0xb) {
    uVar10 = CStringManager::GetString(0x176);
    uVar11 = CStringManager::GetString(0x46c);
    pcVar1 = "2";
    if (iVar5 != 0) {
      pcVar1 = acStack_268;
    }
    pcVar2 = "1";
    if (iVar4 != 0) {
      pcVar2 = acStack_1e8;
    }
    FUN_1001a4238(&local_320,uVar10,pcVar2,pcVar1,acStack_2e8,uVar11);
    _snprintf(local_168,0x100,"%s");
    if (cStack_309 < '\0') {
      operator_delete((void *)CONCAT62(uStack_31e,CONCAT11(uStack_31f,local_320)));
    }
  }
  else {
    CStringManager::GetString(0x176);
    CStringManager::GetString(0x46c);
    _sprintf(local_168,"%s %s-%s / %s %s");
  }
  IGM::SetSWFAccPropText(*(IGM **)puVar7,*(character **)(this + 0x10),local_168,false);
  fVar13 = 0.0;
  if (*(int *)(lVar9 + 0x8538) == 0) {
    local_168[0] = '\0';
    IGM::SetSWFAccPropText(*(IGM **)puVar7,*(character **)(this + 0x18),local_168,false);
    fVar13 = *(float *)(this + 0x8c) + 0.0;
  }
  gameswf::as_value::set_double((as_value *)local_300,(double)(fVar13 + *(float *)(this + 0x70)));
  plVar12 = *(long **)(this + 0x20);
  local_320 = (tu_string)0x1;
  uStack_31f = 0;
  gameswf::tu_string::resize(&local_320,2);
  puVar3 = (undefined2 *)CONCAT17(cStack_309,local_310);
  if (local_320 != (tu_string)0xff) {
    puVar3 = (undefined2 *)((ulong)&local_320 | 1);
  }
  *(undefined1 *)(puVar3 + 1) = 0;
  *puVar3 = 0x795f;
  local_308 = local_308 & 0xfe000000 | 0xffffff;
  (**(code **)(*plVar12 + 0x38))(plVar12,&local_320,local_300);
  if (local_320 == (tu_string)0xff) {
    gameswf::free_internal((void *)CONCAT17(cStack_309,local_310),(long)local_318);
  }
  gameswf::as_value::set_double((as_value *)local_300,(double)(fVar13 + *(float *)(this + 0x74)));
  plVar12 = *(long **)(this + 0x28);
  local_320 = (tu_string)0x1;
  uStack_31f = 0;
  gameswf::tu_string::resize(&local_320,2);
  puVar3 = (undefined2 *)CONCAT17(cStack_309,local_310);
  if (local_320 != (tu_string)0xff) {
    puVar3 = (undefined2 *)((ulong)&local_320 | 1);
  }
  *(undefined1 *)(puVar3 + 1) = 0;
  *puVar3 = 0x795f;
  local_308 = local_308 & 0xfe000000 | 0xffffff;
  (**(code **)(*plVar12 + 0x38))(plVar12,&local_320,local_300);
  if (local_320 == (tu_string)0xff) {
    gameswf::free_internal((void *)CONCAT17(cStack_309,local_310),(long)local_318);
  }
  iVar4 = *(int *)(lVar9 + 0x8540);
  CStringManager::FormatNumber(*(int *)(lVar9 + 0x853c),acStack_1e8,0x80);
  CStringManager::FormatNumber(iVar4,acStack_268,0x80);
  fVar14 = (float)NEON_ucvtf(*(undefined4 *)(lVar9 + 0x8544));
  CStringManager::FormatNumber(fVar14 / 1000.0,acStack_2e8,0x80,0x80,2);
  if (iVar8 == 0xb) {
    uVar10 = CStringManager::GetString(0x177);
    uVar11 = CStringManager::GetString(0x46c);
    FUN_1001a4238(&local_320,uVar10,acStack_1e8,acStack_268,acStack_2e8,uVar11);
    _snprintf(local_168,0x100,"%s");
    if (cStack_309 < '\0') {
      operator_delete((void *)CONCAT62(uStack_31e,CONCAT11(uStack_31f,local_320)));
    }
  }
  else {
    CStringManager::GetString(0x177);
    CStringManager::GetString(0x46c);
    _sprintf(local_168,"%s %s-%s / %s %s");
  }
  IGM::SetSWFAccPropText(*(IGM **)puVar7,*(character **)(this + 0x20),local_168,false);
  local_168[0] = '\0';
  IGM::SetSWFAccPropText(*(IGM **)puVar7,*(character **)(this + 0x28),local_168,false);
  fVar13 = fVar13 + *(float *)(this + 0x8c);
  gameswf::as_value::set_double((as_value *)local_300,(double)(*(float *)(this + 0x78) + fVar13));
  plVar12 = *(long **)(this + 0x30);
  local_320 = (tu_string)0x1;
  uStack_31f = 0;
  gameswf::tu_string::resize(&local_320,2);
  puVar3 = (undefined2 *)CONCAT17(cStack_309,local_310);
  if (local_320 != (tu_string)0xff) {
    puVar3 = (undefined2 *)((ulong)&local_320 | 1);
  }
  *(undefined1 *)(puVar3 + 1) = 0;
  *puVar3 = 0x795f;
  local_308 = local_308 & 0xfe000000 | 0xffffff;
  (**(code **)(*plVar12 + 0x38))(plVar12,&local_320,local_300);
  if (local_320 == (tu_string)0xff) {
    gameswf::free_internal((void *)CONCAT17(cStack_309,local_310),(long)local_318);
  }
  gameswf::as_value::set_double((as_value *)local_300,(double)(fVar13 + *(float *)(this + 0x7c)));
  plVar12 = *(long **)(this + 0x38);
  local_320 = (tu_string)0x1;
  uStack_31f = 0;
  gameswf::tu_string::resize(&local_320,2);
  puVar3 = (undefined2 *)CONCAT17(cStack_309,local_310);
  if (local_320 != (tu_string)0xff) {
    puVar3 = (undefined2 *)((ulong)&local_320 | 1);
  }
  *(undefined1 *)(puVar3 + 1) = 0;
  *puVar3 = 0x795f;
  local_308 = local_308 & 0xfe000000 | 0xffffff;
  (**(code **)(*plVar12 + 0x38))(plVar12,&local_320,local_300);
  if (local_320 == (tu_string)0xff) {
    gameswf::free_internal((void *)CONCAT17(cStack_309,local_310),(long)local_318);
  }
  gameswf::as_value::set_double((as_value *)local_300,(double)(fVar13 + *(float *)(this + 0x80)));
  plVar12 = *(long **)(this + 0x40);
  local_320 = (tu_string)0x1;
  uStack_31f = 0;
  gameswf::tu_string::resize(&local_320,2);
  puVar3 = (undefined2 *)CONCAT17(cStack_309,local_310);
  if (local_320 != (tu_string)0xff) {
    puVar3 = (undefined2 *)((ulong)&local_320 | 1);
  }
  *(undefined1 *)(puVar3 + 1) = 0;
  *puVar3 = 0x795f;
  local_308 = local_308 & 0xfe000000 | 0xffffff;
  (**(code **)(*plVar12 + 0x38))(plVar12,&local_320,local_300);
  if (local_320 == (tu_string)0xff) {
    gameswf::free_internal((void *)CONCAT17(cStack_309,local_310),(long)local_318);
  }
  gameswf::as_value::set_double((as_value *)local_300,(double)(fVar13 + *(float *)(this + 0x84)));
  plVar12 = *(long **)(this + 0x48);
  local_320 = (tu_string)0x1;
  uStack_31f = 0;
  gameswf::tu_string::resize(&local_320,2);
  puVar3 = (undefined2 *)CONCAT17(cStack_309,local_310);
  if (local_320 != (tu_string)0xff) {
    puVar3 = (undefined2 *)((ulong)&local_320 | 1);
  }
  *(undefined1 *)(puVar3 + 1) = 0;
  *puVar3 = 0x795f;
  local_308 = local_308 & 0xfe000000 | 0xffffff;
  (**(code **)(*plVar12 + 0x38))(plVar12,&local_320,local_300);
  if (local_320 == (tu_string)0xff) {
    gameswf::free_internal((void *)CONCAT17(cStack_309,local_310),(long)local_318);
  }
  gameswf::as_value::set_double((as_value *)local_300,(double)(fVar13 + *(float *)(this + 0x88)));
  plVar12 = *(long **)(this + 0x50);
  local_320 = (tu_string)0x1;
  uStack_31f = 0;
  gameswf::tu_string::resize(&local_320,2);
  puVar3 = (undefined2 *)CONCAT17(cStack_309,local_310);
  if (local_320 != (tu_string)0xff) {
    puVar3 = (undefined2 *)((ulong)&local_320 | 1);
  }
  *(undefined1 *)(puVar3 + 1) = 0;
  *puVar3 = 0x795f;
  local_308 = local_308 & 0xfe000000 | 0xffffff;
  (**(code **)(*plVar12 + 0x38))(plVar12,&local_320,local_300);
  if (local_320 == (tu_string)0xff) {
    gameswf::free_internal((void *)CONCAT17(cStack_309,local_310),(long)local_318);
  }
  gameswf::as_value::set_double((as_value *)local_300,(double)(fVar13 + *(float *)(this + 0x68)));
  plVar12 = *(long **)(this + 0x58);
  local_320 = (tu_string)0x1;
  uStack_31f = 0;
  gameswf::tu_string::resize(&local_320,2);
  puVar3 = (undefined2 *)CONCAT17(cStack_309,local_310);
  if (local_320 != (tu_string)0xff) {
    puVar3 = (undefined2 *)((ulong)&local_320 | 1);
  }
  *(undefined1 *)(puVar3 + 1) = 0;
  *puVar3 = 0x795f;
  local_308 = local_308 & 0xfe000000 | 0xffffff;
  (**(code **)(*plVar12 + 0x38))(plVar12,&local_320,local_300);
  if (local_320 == (tu_string)0xff) {
    gameswf::free_internal((void *)CONCAT17(cStack_309,local_310),(long)local_318);
  }
  gameswf::as_value::set_double((as_value *)local_300,(double)(fVar13 + *(float *)(this + 0x6c)));
  plVar12 = *(long **)(this + 0x60);
  local_320 = (tu_string)0x1;
  uStack_31f = 0;
  gameswf::tu_string::resize(&local_320,2);
  puVar3 = (undefined2 *)CONCAT17(cStack_309,local_310);
  if (local_320 != (tu_string)0xff) {
    puVar3 = (undefined2 *)((ulong)&local_320 | 1);
  }
  *(undefined1 *)(puVar3 + 1) = 0;
  *puVar3 = 0x795f;
  local_308 = local_308 & 0xfe000000 | 0xffffff;
  (**(code **)(*plVar12 + 0x38))(plVar12,&local_320,local_300);
  if (local_320 == (tu_string)0xff) {
    gameswf::free_internal((void *)CONCAT17(cStack_309,local_310),(long)local_318);
  }
  uVar6 = *(uint *)(lVar9 + 0x8554);
  CStringManager::FormatNumber(uVar6 & 0x7fffffff,acStack_1e8,0x80);
  CStringManager::FormatNumber(*(float *)(lVar9 + 0x8558),acStack_2e8,0x80,0x80,1);
  if (iVar8 == 0xb) {
    uVar10 = CStringManager::GetString(0x178);
    uVar11 = CStringManager::GetString(0x183);
    FUN_1001a4680(&local_320,uVar10,acStack_1e8,acStack_2e8,uVar11);
    _snprintf(local_168,0x100,"%s");
    if (cStack_309 < '\0') {
      operator_delete((void *)CONCAT62(uStack_31e,CONCAT11(uStack_31f,local_320)));
    }
  }
  else {
    CStringManager::GetString(0x178);
    CStringManager::GetString(0x183);
    _sprintf(local_168,"%s %s (+%s %s)");
  }
  IGM::SetSWFAccPropText
            (*(IGM **)puVar7,*(character **)(this + 0x30),local_168,SUB41(uVar6 >> 0x1f,0));
  CStringManager::FormatNumber(*(int *)(lVar9 + 0x855c),acStack_1e8,0x80);
  CStringManager::FormatNumber(*(float *)(lVar9 + 0x8560) * 100.0,acStack_2e8,0x80,0x80,2);
  if (iVar8 == 0xb) {
    uVar10 = CStringManager::GetString(0x179);
    FUN_1001a22b4(&local_320,uVar10,acStack_1e8,acStack_2e8);
    _snprintf(local_168,0x100,"%s");
    if (cStack_309 < '\0') {
      operator_delete((void *)CONCAT62(uStack_31e,CONCAT11(uStack_31f,local_320)));
    }
  }
  else {
    CStringManager::GetString(0x179);
    _sprintf(local_168,"%s %s (%s%%)");
  }
  IGM::SetSWFAccPropText(*(IGM **)puVar7,*(character **)(this + 0x38),local_168,false);
  if (*(character **)(this + 0x40) != (character *)0x0) {
    fVar13 = (float)NEON_ucvtf((int)(*(float *)(lVar9 + 0x8560) * 100.0));
    RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar7 + 0x28),*(character **)(this + 0x40),
                        0x32 - (int)((fVar13 / 100.0) * 50.0 + 0.5),false);
  }
  CStringManager::FormatNumber(*(int *)(lVar9 + 0x8564),acStack_1e8,0x80);
  CStringManager::FormatNumber(*(float *)(lVar9 + 0x8568) * 100.0,acStack_2e8,0x80,0x80,2);
  if (iVar8 == 0xb) {
    uVar10 = CStringManager::GetString(0x17a);
    FUN_1001a22b4(&local_320,uVar10,acStack_1e8,acStack_2e8);
    _snprintf(local_168,0x100,"%s");
    if (cStack_309 < '\0') {
      operator_delete((void *)CONCAT62(uStack_31e,CONCAT11(uStack_31f,local_320)));
    }
  }
  else {
    CStringManager::GetString(0x17a);
    _sprintf(local_168,"%s %s (%s%%)");
  }
  IGM::SetSWFAccPropText(*(IGM **)puVar7,*(character **)(this + 0x48),local_168,false);
  if (*(character **)(this + 0x50) != (character *)0x0) {
    fVar13 = (float)NEON_ucvtf((int)(*(float *)(lVar9 + 0x8568) * 100.0));
    RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar7 + 0x28),*(character **)(this + 0x50),
                        0x32 - (int)((fVar13 / 100.0) * 50.0 + 0.5),false);
  }
  CStringManager::FormatNumber(*(int *)(lVar9 + 0x856c),acStack_1e8,0x80);
  CStringManager::FormatNumber(*(float *)(lVar9 + 0x8570) * 100.0,acStack_2e8,0x80,0x80,2);
  if (iVar8 == 0xb) {
    uVar10 = CStringManager::GetString(0x182);
    FUN_1001a22b4(&local_320,uVar10,acStack_1e8,acStack_2e8);
    _snprintf(local_168,0x100,"%s");
    if (cStack_309 < '\0') {
      operator_delete((void *)CONCAT62(uStack_31e,CONCAT11(uStack_31f,local_320)));
    }
  }
  else {
    CStringManager::GetString(0x182);
    _sprintf(local_168,"%s %s (%s%%)");
  }
  IGM::SetSWFAccPropText(*(IGM **)puVar7,*(character **)(this + 0x58),local_168,false);
  if (*(character **)(this + 0x60) != (character *)0x0) {
    fVar13 = (float)NEON_ucvtf((int)(*(float *)(lVar9 + 0x8570) * 100.0));
    RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar7 + 0x28),*(character **)(this + 0x60),
                        0x32 - (int)((fVar13 / 100.0) * 50.0 + 0.5),false);
  }
  gameswf::as_value::drop_refs((as_value *)local_300);
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ==== _InitText @ 1001a54a0 ====

/* ChrRangedPage::_InitText() */

void __thiscall ChrRangedPage::_InitText(ChrRangedPage *this)

{
  undefined8 uVar1;
  undefined8 uVar2;
  long lVar3;
  
  lVar3 = *(long *)PTR_s_instance_100f7db78;
  uVar2 = *(undefined8 *)this;
  uVar1 = CStringManager::GetString(0x167);
  BaseMenu::SetSWFText((BaseMenu *)(lVar3 + 8),uVar2,uVar1,0,0,0);
  return;
}



// ==== UpdateProperty @ 1001a54e8 ====

/* ChrRangedPage::UpdateProperty() */

void __thiscall ChrRangedPage::UpdateProperty(ChrRangedPage *this)

{
  undefined2 *puVar1;
  uint uVar2;
  undefined *puVar3;
  int iVar4;
  long lVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  long *plVar8;
  float fVar9;
  tu_string local_320;
  undefined1 uStack_31f;
  undefined6 uStack_31e;
  int local_318;
  undefined7 local_310;
  char cStack_309;
  uint local_308;
  undefined2 local_300 [12];
  char acStack_2e8 [128];
  char acStack_268 [128];
  char acStack_1e8 [128];
  char local_168 [256];
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar5 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  iVar4 = CStringManager::m_nLanguage;
  local_300[0] = 0;
  CStringManager::FormatNumber(*(float *)(lVar5 + 0x85a0),acStack_2e8,0x80,0x80,2);
  if (iVar4 == 0xb) {
    uVar6 = CStringManager::GetString(0x175);
    FUN_1001a0318(&local_320,uVar6,acStack_2e8);
    _snprintf(local_168,0x100,"%s");
    if (cStack_309 < '\0') {
      operator_delete((void *)CONCAT62(uStack_31e,CONCAT11(uStack_31f,local_320)));
    }
  }
  else {
    CStringManager::GetString(0x175);
    _sprintf(local_168,"%s %s");
  }
  puVar3 = PTR_s_instance_100f7db78;
  IGM::SetSWFAccPropText
            (*(IGM **)PTR_s_instance_100f7db78,*(character **)(this + 8),local_168,false);
  CStringManager::FormatNumber(*(int *)(lVar5 + 0x8578),acStack_1e8,0x80);
  CStringManager::FormatNumber(*(int *)(lVar5 + 0x857c),acStack_268,0x80);
  fVar9 = (float)NEON_ucvtf(*(undefined4 *)(lVar5 + 0x8580));
  CStringManager::FormatNumber(fVar9 / 1000.0,acStack_2e8,0x80,0x80,2);
  if (iVar4 == 0xb) {
    uVar6 = CStringManager::GetString(0x17b);
    uVar7 = CStringManager::GetString(0x46c);
    FUN_1001a4238(&local_320,uVar6,acStack_1e8,acStack_268,acStack_2e8,uVar7);
    _snprintf(local_168,0x100,"%s");
    if (cStack_309 < '\0') {
      operator_delete((void *)CONCAT62(uStack_31e,CONCAT11(uStack_31f,local_320)));
    }
  }
  else {
    CStringManager::GetString(0x17b);
    CStringManager::GetString(0x46c);
    _sprintf(local_168,"%s %s-%s / %s %s");
  }
  IGM::SetSWFAccPropText(*(IGM **)puVar3,*(character **)(this + 0x10),local_168,false);
  fVar9 = 0.0;
  if (*(int *)(lVar5 + 0x858c) == 0) {
    local_168[0] = '\0';
    IGM::SetSWFAccPropText(*(IGM **)puVar3,*(character **)(this + 0x20),local_168,false);
    fVar9 = *(float *)(this + 0x80) + 0.0;
  }
  fVar9 = fVar9 + *(float *)(this + 0x84);
  gameswf::as_value::set_double((as_value *)local_300,(double)(fVar9 + *(float *)(this + 0x6c)));
  plVar8 = *(long **)(this + 0x28);
  local_320 = (tu_string)0x1;
  uStack_31f = 0;
  gameswf::tu_string::resize(&local_320,2);
  puVar1 = (undefined2 *)CONCAT17(cStack_309,local_310);
  if (local_320 != (tu_string)0xff) {
    puVar1 = (undefined2 *)((ulong)&local_320 | 1);
  }
  *(undefined1 *)(puVar1 + 1) = 0;
  *puVar1 = 0x795f;
  local_308 = local_308 & 0xfe000000 | 0xffffff;
  (**(code **)(*plVar8 + 0x38))(plVar8,&local_320,local_300);
  if (local_320 == (tu_string)0xff) {
    gameswf::free_internal((void *)CONCAT17(cStack_309,local_310),(long)local_318);
  }
  gameswf::as_value::set_double((as_value *)local_300,(double)(fVar9 + *(float *)(this + 0x70)));
  plVar8 = *(long **)(this + 0x30);
  local_320 = (tu_string)0x1;
  uStack_31f = 0;
  gameswf::tu_string::resize(&local_320,2);
  puVar1 = (undefined2 *)CONCAT17(cStack_309,local_310);
  if (local_320 != (tu_string)0xff) {
    puVar1 = (undefined2 *)((ulong)&local_320 | 1);
  }
  *(undefined1 *)(puVar1 + 1) = 0;
  *puVar1 = 0x795f;
  local_308 = local_308 & 0xfe000000 | 0xffffff;
  (**(code **)(*plVar8 + 0x38))(plVar8,&local_320,local_300);
  if (local_320 == (tu_string)0xff) {
    gameswf::free_internal((void *)CONCAT17(cStack_309,local_310),(long)local_318);
  }
  gameswf::as_value::set_double((as_value *)local_300,(double)(fVar9 + *(float *)(this + 0x74)));
  plVar8 = *(long **)(this + 0x38);
  local_320 = (tu_string)0x1;
  uStack_31f = 0;
  gameswf::tu_string::resize(&local_320,2);
  puVar1 = (undefined2 *)CONCAT17(cStack_309,local_310);
  if (local_320 != (tu_string)0xff) {
    puVar1 = (undefined2 *)((ulong)&local_320 | 1);
  }
  *(undefined1 *)(puVar1 + 1) = 0;
  *puVar1 = 0x795f;
  local_308 = local_308 & 0xfe000000 | 0xffffff;
  (**(code **)(*plVar8 + 0x38))(plVar8,&local_320,local_300);
  if (local_320 == (tu_string)0xff) {
    gameswf::free_internal((void *)CONCAT17(cStack_309,local_310),(long)local_318);
  }
  gameswf::as_value::set_double((as_value *)local_300,(double)(fVar9 + *(float *)(this + 0x78)));
  plVar8 = *(long **)(this + 0x40);
  local_320 = (tu_string)0x1;
  uStack_31f = 0;
  gameswf::tu_string::resize(&local_320,2);
  puVar1 = (undefined2 *)CONCAT17(cStack_309,local_310);
  if (local_320 != (tu_string)0xff) {
    puVar1 = (undefined2 *)((ulong)&local_320 | 1);
  }
  *(undefined1 *)(puVar1 + 1) = 0;
  *puVar1 = 0x795f;
  local_308 = local_308 & 0xfe000000 | 0xffffff;
  (**(code **)(*plVar8 + 0x38))(plVar8,&local_320,local_300);
  if (local_320 == (tu_string)0xff) {
    gameswf::free_internal((void *)CONCAT17(cStack_309,local_310),(long)local_318);
  }
  gameswf::as_value::set_double((as_value *)local_300,(double)(fVar9 + *(float *)(this + 0x7c)));
  plVar8 = *(long **)(this + 0x48);
  local_320 = (tu_string)0x1;
  uStack_31f = 0;
  gameswf::tu_string::resize(&local_320,2);
  puVar1 = (undefined2 *)CONCAT17(cStack_309,local_310);
  if (local_320 != (tu_string)0xff) {
    puVar1 = (undefined2 *)((ulong)&local_320 | 1);
  }
  *(undefined1 *)(puVar1 + 1) = 0;
  *puVar1 = 0x795f;
  local_308 = local_308 & 0xfe000000 | 0xffffff;
  (**(code **)(*plVar8 + 0x38))(plVar8,&local_320,local_300);
  if (local_320 == (tu_string)0xff) {
    gameswf::free_internal((void *)CONCAT17(cStack_309,local_310),(long)local_318);
  }
  gameswf::as_value::set_double((as_value *)local_300,(double)(fVar9 + *(float *)(this + 0x60)));
  plVar8 = *(long **)(this + 0x50);
  local_320 = (tu_string)0x1;
  uStack_31f = 0;
  gameswf::tu_string::resize(&local_320,2);
  puVar1 = (undefined2 *)CONCAT17(cStack_309,local_310);
  if (local_320 != (tu_string)0xff) {
    puVar1 = (undefined2 *)((ulong)&local_320 | 1);
  }
  *(undefined1 *)(puVar1 + 1) = 0;
  *puVar1 = 0x795f;
  local_308 = local_308 & 0xfe000000 | 0xffffff;
  (**(code **)(*plVar8 + 0x38))(plVar8,&local_320,local_300);
  if (local_320 == (tu_string)0xff) {
    gameswf::free_internal((void *)CONCAT17(cStack_309,local_310),(long)local_318);
  }
  gameswf::as_value::set_double((as_value *)local_300,(double)(fVar9 + *(float *)(this + 100)));
  plVar8 = *(long **)(this + 0x58);
  local_320 = (tu_string)0x1;
  uStack_31f = 0;
  gameswf::tu_string::resize(&local_320,2);
  puVar1 = (undefined2 *)CONCAT17(cStack_309,local_310);
  if (local_320 != (tu_string)0xff) {
    puVar1 = (undefined2 *)((ulong)&local_320 | 1);
  }
  *(undefined1 *)(puVar1 + 1) = 0;
  *puVar1 = 0x795f;
  local_308 = local_308 & 0xfe000000 | 0xffffff;
  (**(code **)(*plVar8 + 0x38))(plVar8,&local_320,local_300);
  if (local_320 == (tu_string)0xff) {
    gameswf::free_internal((void *)CONCAT17(cStack_309,local_310),(long)local_318);
  }
  *(undefined1 *)(*(long *)(this + 0x18) + 0x103) = 0;
  uVar2 = *(uint *)(lVar5 + 0x8598);
  CStringManager::FormatNumber(uVar2 & 0x7fffffff,acStack_1e8,0x80);
  CStringManager::FormatNumber(*(float *)(lVar5 + 0x859c),acStack_2e8,0x80,0x80,1);
  if (iVar4 == 0xb) {
    uVar6 = CStringManager::GetString(0x178);
    uVar7 = CStringManager::GetString(0x183);
    FUN_1001a4680(&local_320,uVar6,acStack_1e8,acStack_2e8,uVar7);
    _snprintf(local_168,0x100,"%s");
    if (cStack_309 < '\0') {
      operator_delete((void *)CONCAT62(uStack_31e,CONCAT11(uStack_31f,local_320)));
    }
  }
  else {
    CStringManager::GetString(0x178);
    CStringManager::GetString(0x183);
    _sprintf(local_168,"%s %s (+%s %s)");
  }
  IGM::SetSWFAccPropText
            (*(IGM **)puVar3,*(character **)(this + 0x28),local_168,SUB41(uVar2 >> 0x1f,0));
  CStringManager::FormatNumber(*(int *)(lVar5 + 0x855c),acStack_1e8,0x80);
  CStringManager::FormatNumber(*(float *)(lVar5 + 0x8590) * 100.0,acStack_2e8,0x80,0x80,2);
  if (iVar4 == 0xb) {
    uVar6 = CStringManager::GetString(0x179);
    FUN_1001a22b4(&local_320,uVar6,acStack_1e8,acStack_2e8);
    _snprintf(local_168,0x100,"%s");
    if (cStack_309 < '\0') {
      operator_delete((void *)CONCAT62(uStack_31e,CONCAT11(uStack_31f,local_320)));
    }
  }
  else {
    CStringManager::GetString(0x179);
    _sprintf(local_168,"%s %s (%s%%)");
  }
  IGM::SetSWFAccPropText(*(IGM **)puVar3,*(character **)(this + 0x30),local_168,false);
  if (*(character **)(this + 0x38) != (character *)0x0) {
    fVar9 = (float)NEON_ucvtf((int)(*(float *)(lVar5 + 0x8590) * 100.0));
    RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar3 + 0x28),*(character **)(this + 0x38),
                        0x32 - (int)((fVar9 / 100.0) * 50.0 + 0.5),false);
  }
  CStringManager::FormatNumber(*(int *)(lVar5 + 0x8564),acStack_1e8,0x80);
  CStringManager::FormatNumber(*(float *)(lVar5 + 0x8568) * 100.0,acStack_2e8,0x80,0x80,2);
  if (iVar4 == 0xb) {
    uVar6 = CStringManager::GetString(0x17a);
    FUN_1001a22b4(&local_320,uVar6,acStack_1e8,acStack_2e8);
    _snprintf(local_168,0x100,"%s");
    if (cStack_309 < '\0') {
      operator_delete((void *)CONCAT62(uStack_31e,CONCAT11(uStack_31f,local_320)));
    }
  }
  else {
    CStringManager::GetString(0x17a);
    _sprintf(local_168,"%s %s (%s%%)");
  }
  IGM::SetSWFAccPropText(*(IGM **)puVar3,*(character **)(this + 0x40),local_168,false);
  if (*(character **)(this + 0x48) != (character *)0x0) {
    fVar9 = (float)NEON_ucvtf((int)(*(float *)(lVar5 + 0x8568) * 100.0));
    RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar3 + 0x28),*(character **)(this + 0x48),
                        0x32 - (int)((fVar9 / 100.0) * 50.0 + 0.5),false);
  }
  CStringManager::FormatNumber(*(int *)(lVar5 + 0x856c),acStack_1e8,0x80);
  CStringManager::FormatNumber(*(float *)(lVar5 + 0x8570) * 100.0,acStack_2e8,0x80,0x80,2);
  if (iVar4 == 0xb) {
    uVar6 = CStringManager::GetString(0x182);
    FUN_1001a22b4(&local_320,uVar6,acStack_1e8,acStack_2e8);
    _snprintf(local_168,0x100,"%s");
    if (cStack_309 < '\0') {
      operator_delete((void *)CONCAT62(uStack_31e,CONCAT11(uStack_31f,local_320)));
    }
  }
  else {
    CStringManager::GetString(0x182);
    _sprintf(local_168,"%s %s (%s%%)");
  }
  IGM::SetSWFAccPropText(*(IGM **)puVar3,*(character **)(this + 0x50),local_168,false);
  if (*(character **)(this + 0x58) != (character *)0x0) {
    fVar9 = (float)NEON_ucvtf((int)(*(float *)(lVar5 + 0x8570) * 100.0));
    RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar3 + 0x28),*(character **)(this + 0x58),
                        0x32 - (int)((fVar9 / 100.0) * 50.0 + 0.5),false);
  }
  gameswf::as_value::drop_refs((as_value *)local_300);
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ==== _InitText @ 1001a6600 ====

/* ChrSpellPage::_InitText() */

void __thiscall ChrSpellPage::_InitText(ChrSpellPage *this)

{
  undefined *puVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  long lVar4;
  
  puVar1 = PTR_s_instance_100f7db78;
  lVar4 = *(long *)PTR_s_instance_100f7db78;
  uVar3 = *(undefined8 *)this;
  uVar2 = CStringManager::GetString(0x16a);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 8);
  uVar2 = CStringManager::GetString(0x17c);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  return;
}



// ==== UpdateProperty @ 1001a6680 ====

/* ChrSpellPage::UpdateProperty() */

void __thiscall ChrSpellPage::UpdateProperty(ChrSpellPage *this)

{
  undefined *puVar1;
  int iVar2;
  bool bVar3;
  long lVar4;
  undefined8 uVar5;
  float fVar6;
  void *local_260 [2];
  char local_249;
  char acStack_248 [128];
  void *local_1c8 [2];
  char local_1b1;
  char acStack_148 [256];
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar4 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  iVar2 = CStringManager::m_nLanguage;
  puVar1 = PTR_s_instance_100f7db78;
  bVar3 = CStringManager::m_nLanguage == 0xb;
  IGM::SetSWFAccPropText
            (*(IGM **)PTR_s_instance_100f7db78,*(character **)(this + 0x10),
             *(uint *)(lVar4 + 0x85a4),true,(char *)0x0);
  IGM::SetSWFAccPropText
            (*(IGM **)puVar1,*(character **)(this + 0x18),*(uint *)(lVar4 + 0x85a8),true,(char *)0x0
            );
  IGM::SetSWFAccPropText
            (*(IGM **)puVar1,*(character **)(this + 0x30),*(uint *)(lVar4 + 0x85ac),true,(char *)0x0
            );
  IGM::SetSWFAccPropText
            (*(IGM **)puVar1,*(character **)(this + 0x38),*(uint *)(lVar4 + 0x85b0),true,(char *)0x0
            );
  IGM::SetSWFAccPropText
            (*(IGM **)puVar1,*(character **)(this + 0x20),*(uint *)(lVar4 + 0x85b4),true,(char *)0x0
            );
  IGM::SetSWFAccPropText
            (*(IGM **)puVar1,*(character **)(this + 0x28),*(uint *)(lVar4 + 0x85b8),true,(char *)0x0
            );
  CStringManager::FormatNumber(*(int *)(lVar4 + 0x85bc),acStack_248,0x80);
  if (bVar3) {
    uVar5 = CStringManager::GetString(0x17d);
    FUN_1001a0318(local_1c8,uVar5,acStack_248);
    _snprintf(acStack_148,0x100,"%s");
    if (local_1b1 < '\0') {
      operator_delete(local_1c8[0]);
    }
  }
  else {
    CStringManager::GetString(0x17d);
    _sprintf(acStack_148,"%s %s");
  }
  IGM::SetSWFAccPropText(*(IGM **)puVar1,*(character **)(this + 0x40),acStack_148,false);
  CStringManager::FormatNumber(*(int *)(lVar4 + 0x85c0),acStack_248,0x80);
  CStringManager::FormatNumber(*(float *)(lVar4 + 0x85cc) * 100.0,(char *)local_1c8,0x80,0x80,1);
  if (iVar2 == 0xb) {
    uVar5 = CStringManager::GetString(0x179);
    FUN_1001a22b4(local_260,uVar5,acStack_248,local_1c8);
    _snprintf(acStack_148,0x100,"%s");
    if (local_249 < '\0') {
      operator_delete(local_260[0]);
    }
  }
  else {
    CStringManager::GetString(0x179);
    _sprintf(acStack_148,"%s %s (%s%%)");
  }
  IGM::SetSWFAccPropText(*(IGM **)puVar1,*(character **)(this + 0x50),acStack_148,false);
  if (*(character **)(this + 0x68) != (character *)0x0) {
    fVar6 = (float)NEON_ucvtf((int)(*(float *)(lVar4 + 0x85cc) * 100.0));
    RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar1 + 0x28),*(character **)(this + 0x68),
                        0x32 - (int)((fVar6 / 100.0) * 50.0 + 0.5),false);
  }
  CStringManager::FormatNumber(*(int *)(lVar4 + 0x85c4),acStack_248,0x80);
  CStringManager::FormatNumber(*(float *)(lVar4 + 0x85d0) * 100.0,(char *)local_1c8,0x80,0x80,1);
  if (iVar2 == 0xb) {
    uVar5 = CStringManager::GetString(0x17a);
    FUN_1001a22b4(local_260,uVar5,acStack_248,local_1c8);
    _snprintf(acStack_148,0x100,"%s");
    if (local_249 < '\0') {
      operator_delete(local_260[0]);
    }
  }
  else {
    CStringManager::GetString(0x17a);
    _sprintf(acStack_148,"%s %s (%s%%)");
  }
  IGM::SetSWFAccPropText(*(IGM **)puVar1,*(character **)(this + 0x70),acStack_148,false);
  if (*(character **)(this + 0x88) != (character *)0x0) {
    fVar6 = (float)NEON_ucvtf((int)(*(float *)(lVar4 + 0x85d0) * 100.0));
    RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar1 + 0x28),*(character **)(this + 0x88),
                        0x32 - (int)((fVar6 / 100.0) * 50.0 + 0.5),false);
  }
  CStringManager::FormatNumber(*(int *)(lVar4 + 0x85c8),acStack_248,0x80);
  CStringManager::FormatNumber(*(float *)(lVar4 + 0x85d4) * 100.0,(char *)local_1c8,0x80,0x80,1);
  if (iVar2 == 0xb) {
    uVar5 = CStringManager::GetString(0x182);
    FUN_1001a22b4(local_260,uVar5,acStack_248,local_1c8);
    _snprintf(acStack_148,0x100,"%s");
    if (local_249 < '\0') {
      operator_delete(local_260[0]);
    }
  }
  else {
    CStringManager::GetString(0x182);
    _sprintf(acStack_148,"%s %s (%s%%)");
  }
  IGM::SetSWFAccPropText(*(IGM **)puVar1,*(character **)(this + 0x90),acStack_148,false);
  if (*(character **)(this + 0x98) != (character *)0x0) {
    fVar6 = (float)NEON_ucvtf((int)(*(float *)(lVar4 + 0x85d4) * 100.0));
    RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar1 + 0x28),*(character **)(this + 0x98),
                        0x32 - (int)((fVar6 / 100.0) * 50.0 + 0.5),false);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ==== _InitText @ 1001a1924 ====

/* ChrDefensePage::_InitText() */

void __thiscall ChrDefensePage::_InitText(ChrDefensePage *this)

{
  undefined *puVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  long lVar4;
  
  puVar1 = PTR_s_instance_100f7db78;
  lVar4 = *(long *)PTR_s_instance_100f7db78;
  uVar3 = *(undefined8 *)(this + 0x40);
  uVar2 = CStringManager::GetString(0x16e);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x100);
  uVar2 = CStringManager::GetString(0x73);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x110);
  uVar2 = CStringManager::GetString(0x621);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0x120);
  uVar2 = CStringManager::GetString(0x64a);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  lVar4 = *(long *)puVar1;
  uVar3 = *(undefined8 *)(this + 0xf8);
  uVar2 = CStringManager::GetString(0x18b);
  BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar3,uVar2,0,0,0);
  return;
}



// ==== UpdateProperty @ 1001a1a28 ====

/* WARNING: Removing unreachable block (ram,0x0001001a1aec) */
/* ChrDefensePage::UpdateProperty() */

void __thiscall ChrDefensePage::UpdateProperty(ChrDefensePage *this)

{
  undefined *puVar1;
  int iVar2;
  bool bVar3;
  long lVar4;
  undefined8 uVar5;
  float fVar6;
  void *local_260;
  float local_258;
  float fStack_254;
  char local_249;
  char acStack_248 [256];
  char acStack_148 [128];
  char local_c8 [128];
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar4 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  iVar2 = CStringManager::m_nLanguage;
  bVar3 = CStringManager::m_nLanguage == 0xb;
  CStringManager::FormatNumber(*(float *)(lVar4 + 0x85d8) * 100.0,acStack_148,0x80,0x80,2);
  if (bVar3) {
    uVar5 = CStringManager::GetString(0x181);
    FUN_1001a214c(local_c8,uVar5,acStack_148);
    _snprintf(acStack_248,0x100,"%s");
  }
  else {
    CStringManager::GetString(0x181);
    _sprintf(acStack_248,"%s %s%%");
  }
  puVar1 = PTR_s_instance_100f7db78;
  IGM::SetSWFAccPropText
            (*(IGM **)PTR_s_instance_100f7db78,*(character **)(this + 0x48),acStack_248,false);
  if (*(character **)(this + 0x90) != (character *)0x0) {
    fVar6 = (float)NEON_ucvtf((int)(*(float *)(lVar4 + 0x85d8) * 100.0));
    RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar1 + 0x28),*(character **)(this + 0x90),
                        0x32 - (int)((fVar6 / 100.0) * 50.0 + 0.5),false);
  }
  IGM::SetSWFAccPropText
            (*(IGM **)puVar1,*(character **)(this + 0x60),*(uint *)(lVar4 + 0x85f8),true,(char *)0x0
            );
  IGM::SetSWFAccPropText
            (*(IGM **)puVar1,*(character **)(this + 0x68),*(uint *)(lVar4 + 0x85fc),true,(char *)0x0
            );
  IGM::SetSWFAccPropText
            (*(IGM **)puVar1,*(character **)(this + 0x78),*(uint *)(lVar4 + 0x8600),true,(char *)0x0
            );
  IGM::SetSWFAccPropText
            (*(IGM **)puVar1,*(character **)(this + 0x88),*(uint *)(lVar4 + 0x8604),true,(char *)0x0
            );
  IGM::SetSWFAccPropText
            (*(IGM **)puVar1,*(character **)(this + 0x70),*(uint *)(lVar4 + 0x8608),true,(char *)0x0
            );
  IGM::SetSWFAccPropText
            (*(IGM **)puVar1,*(character **)(this + 0x80),*(uint *)(lVar4 + 0x860c),true,(char *)0x0
            );
  CStringManager::FormatNumber(*(int *)(lVar4 + 0x85dc),local_c8,0x80);
  CStringManager::FormatNumber(*(float *)(lVar4 + 0x85ec) * 100.0,acStack_148,0x80,0x80,1);
  if (iVar2 == 0xb) {
    uVar5 = CStringManager::GetString(0x17e);
    FUN_1001a22b4(&local_260,uVar5,local_c8,acStack_148);
    _snprintf(acStack_248,0x100,"%s");
    if (local_249 < '\0') {
      operator_delete(local_260);
    }
  }
  else {
    CStringManager::GetString(0x17e);
    _sprintf(acStack_248,"%s %s (%s%%)");
  }
  IGM::SetSWFAccPropText(*(IGM **)puVar1,*(character **)(this + 0x98),acStack_248,false);
  if (*(character **)(this + 0xb0) != (character *)0x0) {
    fVar6 = (float)NEON_ucvtf((int)(*(float *)(lVar4 + 0x85ec) * 100.0));
    RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar1 + 0x28),*(character **)(this + 0xb0),
                        0x32 - (int)((fVar6 / 100.0) * 50.0 + 0.5),false);
  }
  CStringManager::FormatNumber(*(int *)(lVar4 + 0x85e0),local_c8,0x80);
  CStringManager::FormatNumber(*(float *)(lVar4 + 0x85f0) * 100.0,acStack_148,0x80,0x80,1);
  if (iVar2 == 0xb) {
    uVar5 = CStringManager::GetString(0x17f);
    FUN_1001a22b4(&local_260,uVar5,local_c8,acStack_148);
    _snprintf(acStack_248,0x100,"%s");
    if (local_249 < '\0') {
      operator_delete(local_260);
    }
  }
  else {
    CStringManager::GetString(0x17f);
    _sprintf(acStack_248,"%s %s (%s%%)");
  }
  IGM::SetSWFAccPropText(*(IGM **)puVar1,*(character **)(this + 0xb8),acStack_248,false);
  if (*(character **)(this + 0xd0) != (character *)0x0) {
    fVar6 = (float)NEON_ucvtf((int)(*(float *)(lVar4 + 0x85f0) * 100.0));
    RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar1 + 0x28),*(character **)(this + 0xd0),
                        0x32 - (int)((fVar6 / 100.0) * 50.0 + 0.5),false);
  }
  CStringManager::FormatNumber(*(int *)(lVar4 + 0x85e4),local_c8,0x80);
  CStringManager::FormatNumber(*(float *)(lVar4 + 0x85f4) * 100.0,acStack_148,0x80,0x80,1);
  if (iVar2 == 0xb) {
    uVar5 = CStringManager::GetString(0x180);
    FUN_1001a22b4(&local_260,uVar5,local_c8,acStack_148);
    _snprintf(acStack_248,0x100,"%s");
    if (local_249 < '\0') {
      operator_delete(local_260);
    }
  }
  else {
    CStringManager::GetString(0x180);
    _sprintf(acStack_248,"%s %s (%s%%)");
  }
  IGM::SetSWFAccPropText(*(IGM **)puVar1,*(character **)(this + 0xd8),acStack_248,false);
  if (*(character **)(this + 0xf0) != (character *)0x0) {
    fVar6 = (float)NEON_ucvtf((int)(*(float *)(lVar4 + 0x85f4) * 100.0));
    RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar1 + 0x28),*(character **)(this + 0xf0),
                        0x32 - (int)((fVar6 / 100.0) * 50.0 + 0.5),false);
  }
  IGM::SetSWFAccPropText
            (*(IGM **)puVar1,*(character **)(this + 0x108),*(uint *)(lVar4 + 0x8520),true,
             (char *)0x0);
  IGM::SetSWFAccPropText
            (*(IGM **)puVar1,*(character **)(this + 0x128),*(uint *)(lVar4 + 0x8628),true,
             (char *)0x0);
  CStringManager::FormatNumber(*(float *)(lVar4 + 0x862c) * 100.0,acStack_148,0x80,0x80,1);
  if (iVar2 == 0xb) {
    uVar5 = CStringManager::GetString(0x64b);
    FUN_1001a214c(&local_260,uVar5,acStack_148);
    _snprintf(acStack_248,0x100,"%s");
    if (local_249 < '\0') {
      operator_delete(local_260);
    }
  }
  else {
    CStringManager::GetString(0x64b);
    _sprintf(acStack_248,"%s %s%%");
  }
  IGM::SetSWFAccPropText(*(IGM **)puVar1,*(character **)(this + 0x130),acStack_248,false);
  if (*(character **)(this + 0x138) != (character *)0x0) {
    fVar6 = (float)NEON_ucvtf((int)(*(float *)(lVar4 + 0x862c) * 100.0));
    RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar1 + 0x28),*(character **)(this + 0x138),
                        0x32 - (int)((fVar6 / 100.0) * 50.0 + 0.5),false);
  }
  if (((byte)this[0x38] & 1) == 0) {
    (**(code **)(**(long **)(this + 0x10) + 0x260))(*(long **)(this + 0x10),&local_260);
    (**(code **)(**(long **)(this + 0x30) + 0x48))((fStack_254 - local_258) / 20.0);
    this[0x38] = (ChrDefensePage)0x1;
  }
  IGM::SetSWFAccPropText
            (*(IGM **)puVar1,*(character **)(this + 0x118),*(uint *)(lVar4 + 0x85e8),true,
             (char *)0x0);
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_48) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



