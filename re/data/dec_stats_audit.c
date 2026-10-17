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



