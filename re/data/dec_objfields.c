// ==== SetU32Value @ 1001267dc ====

/* Object::SetU32Value(unsigned int, INetPacket&) */

void __thiscall Object::SetU32Value(Object *this,uint param_1,INetPacket *param_2)

{
  ulong uVar1;
  uint uVar2;
  undefined *puVar3;
  long lVar4;
  long *plVar5;
  uint *puVar6;
  ulong uVar7;
  
  uVar1 = *(long *)(param_2 + 0x18) + 4;
  uVar7 = *(ulong *)(param_2 + 0x28);
  if (uVar7 < uVar1) {
    puVar6 = (uint *)(*(long *)(this + 0x18) + (ulong)param_1 * 4);
  }
  else {
    uVar2 = *(uint *)(*(long *)(param_2 + 0x10) + *(long *)(param_2 + 0x18));
    uVar7 = (ulong)uVar2;
    *(ulong *)(param_2 + 0x18) = uVar1;
    puVar6 = (uint *)(*(long *)(this + 0x18) + (ulong)param_1 * 4);
    if (*puVar6 == uVar2) {
      return;
    }
  }
  *puVar6 = (uint)uVar7;
  puVar3 = PTR_s_instance_100f7dbe0;
  if ((((*(ObjectMgr **)PTR_s_instance_100f7dbe0 != (ObjectMgr *)0x0) &&
       (lVar4 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0), lVar4 != 0)) &&
      (lVar4 = ObjectMgr::GetHero(*(ObjectMgr **)puVar3), param_1 == 3)) &&
     (((*(long *)(lVar4 + 8) == *(long *)(this + 8) &&
       (lVar4 = ObjectMgr::GetHero(*(ObjectMgr **)puVar3),
       4 < *(uint *)(*(long *)(lVar4 + 0x18) + 0xc))) &&
      (plVar5 = *(long **)(*(long *)PTR_s_instance_100f7db78 + 0x5d0), plVar5 != (long *)0x0)))) {
                    /* WARNING: Could not recover jumptable at 0x0001001268b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*plVar5 + 0x88))(plVar5,1,1);
    return;
  }
  return;
}



// ==== SetU32Value @ 1001268cc ====

/* Object::SetU32Value(unsigned int, unsigned int) */

void __thiscall Object::SetU32Value(Object *this,uint param_1,uint param_2)

{
  undefined *puVar1;
  long lVar2;
  long *plVar3;
  
  if (*(uint *)(*(long *)(this + 0x18) + (ulong)param_1 * 4) != param_2) {
    *(uint *)(*(long *)(this + 0x18) + (ulong)param_1 * 4) = param_2;
    puVar1 = PTR_s_instance_100f7dbe0;
    if ((((*(ObjectMgr **)PTR_s_instance_100f7dbe0 != (ObjectMgr *)0x0) &&
         (lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0), lVar2 != 0)) &&
        (lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)puVar1), param_1 == 3)) &&
       (((*(long *)(lVar2 + 8) == *(long *)(this + 8) &&
         (lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)puVar1),
         4 < *(uint *)(*(long *)(lVar2 + 0x18) + 0xc))) &&
        (plVar3 = *(long **)(*(long *)PTR_s_instance_100f7db78 + 0x5d0), plVar3 != (long *)0x0)))) {
                    /* WARNING: Could not recover jumptable at 0x000100126978. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(*plVar3 + 0x88))(plVar3,1,1);
      return;
    }
  }
  return;
}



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



// ==== LoadFromVipInfoPacket @ 10013286c ====

/* Player::LoadFromVipInfoPacket(INetPacket&) */

void __thiscall Player::LoadFromVipInfoPacket(Player *this,INetPacket *param_1)

{
  long lVar1;
  ulong uVar2;
  ulong uVar3;
  long lVar4;
  
  lVar1 = *(long *)(param_1 + 0x18);
  uVar3 = lVar1 + 4;
  uVar2 = *(ulong *)(param_1 + 0x28);
  if (uVar2 < uVar3) {
    if (uVar3 <= uVar2) goto LAB_1001328d4;
LAB_100132888:
    if (uVar3 <= uVar2) goto LAB_1001328fc;
LAB_100132890:
    if (uVar3 <= uVar2) goto LAB_100132924;
LAB_100132898:
    if (uVar3 <= uVar2) goto LAB_10013294c;
  }
  else {
    *(undefined4 *)(this + 0x6dc) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132888;
LAB_1001328d4:
    *(undefined4 *)(this + 0x6e0) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132890;
LAB_1001328fc:
    *(undefined4 *)(this + 0x6e4) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132898;
LAB_100132924:
    *(undefined4 *)(this + 0x6e8) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar3 <= uVar2) {
LAB_10013294c:
      *(undefined4 *)(this + 0x6ec) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
      lVar4 = *(long *)(param_1 + 0x18);
      lVar1 = lVar4 + 4;
      *(long *)(param_1 + 0x18) = lVar1;
      if (*(ulong *)(param_1 + 0x28) < lVar4 + 8U) {
        return;
      }
      goto LAB_100132974;
    }
  }
  if (uVar2 < uVar3) {
    return;
  }
LAB_100132974:
  *(undefined4 *)(this + 0x6f0) = *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
  *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
  return;
}



// ==== LoadEquipAppearanceFromPacket @ 100132d50 ====

/* Player::LoadEquipAppearanceFromPacket(INetPacket&) */

void __thiscall Player::LoadEquipAppearanceFromPacket(Player *this,INetPacket *param_1)

{
  long lVar1;
  ulong uVar2;
  ulong uVar3;
  long lVar4;
  
  lVar1 = *(long *)(param_1 + 0x18);
  uVar3 = lVar1 + 4;
  uVar2 = *(ulong *)(param_1 + 0x28);
  if (uVar2 < uVar3) {
    if (uVar3 <= uVar2) goto LAB_100132e44;
LAB_100132d6c:
    if (uVar3 <= uVar2) goto LAB_100132e70;
LAB_100132d74:
    if (uVar3 <= uVar2) goto LAB_100132e9c;
LAB_100132d7c:
    if (uVar3 <= uVar2) goto LAB_100132ec8;
LAB_100132d84:
    if (uVar3 <= uVar2) goto LAB_100132ef4;
LAB_100132d8c:
    if (uVar3 <= uVar2) goto LAB_100132f20;
LAB_100132d94:
    if (uVar3 <= uVar2) goto LAB_100132f4c;
LAB_100132d9c:
    if (uVar3 <= uVar2) goto LAB_100132f78;
LAB_100132da4:
    if (uVar3 <= uVar2) goto LAB_100132fa4;
LAB_100132dac:
    if (uVar3 <= uVar2) goto LAB_100132fd0;
LAB_100132db4:
    if (uVar3 <= uVar2) goto LAB_100132ffc;
LAB_100132dbc:
    if (uVar3 <= uVar2) goto LAB_100133028;
LAB_100132dc4:
    if (uVar3 <= uVar2) goto LAB_100133054;
LAB_100132dcc:
    if (uVar3 <= uVar2) goto LAB_100133080;
LAB_100132dd4:
    if (uVar3 <= uVar2) goto LAB_1001330ac;
LAB_100132ddc:
    if (uVar3 <= uVar2) goto LAB_1001330d8;
LAB_100132de4:
    if (uVar3 <= uVar2) goto LAB_100133104;
LAB_100132dec:
    if (uVar3 <= uVar2) goto LAB_100133130;
LAB_100132df4:
    if (uVar3 <= uVar2) goto LAB_10013315c;
LAB_100132dfc:
    if (uVar3 <= uVar2) goto LAB_100133188;
LAB_100132e04:
    if (uVar3 <= uVar2) {
LAB_1001331b4:
      *(undefined4 *)(*(long *)(this + 0x18) + 0xe0) =
           *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
      lVar4 = *(long *)(param_1 + 0x18);
      lVar1 = lVar4 + 4;
      *(long *)(param_1 + 0x18) = lVar1;
      if (*(ulong *)(param_1 + 0x28) < lVar4 + 8U) {
        return;
      }
      goto LAB_1001331e0;
    }
  }
  else {
    *(undefined4 *)(*(long *)(this + 0x18) + 0x98) =
         *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132d6c;
LAB_100132e44:
    *(undefined4 *)(*(long *)(this + 0x18) + 0x9c) =
         *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132d74;
LAB_100132e70:
    *(undefined4 *)(*(long *)(this + 0x18) + 0xa0) =
         *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132d7c;
LAB_100132e9c:
    *(undefined4 *)(*(long *)(this + 0x18) + 0xa4) =
         *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132d84;
LAB_100132ec8:
    *(undefined4 *)(*(long *)(this + 0x18) + 0xa8) =
         *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132d8c;
LAB_100132ef4:
    *(undefined4 *)(*(long *)(this + 0x18) + 0xac) =
         *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132d94;
LAB_100132f20:
    *(undefined4 *)(*(long *)(this + 0x18) + 0xb0) =
         *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132d9c;
LAB_100132f4c:
    *(undefined4 *)(*(long *)(this + 0x18) + 0xb4) =
         *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132da4;
LAB_100132f78:
    *(undefined4 *)(*(long *)(this + 0x18) + 0xb8) =
         *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132dac;
LAB_100132fa4:
    *(undefined4 *)(*(long *)(this + 0x18) + 100) =
         *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132db4;
LAB_100132fd0:
    *(undefined4 *)(*(long *)(this + 0x18) + 0x68) =
         *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132dbc;
LAB_100132ffc:
    *(undefined4 *)(*(long *)(this + 0x18) + 0xc0) =
         *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132dc4;
LAB_100133028:
    *(undefined4 *)(*(long *)(this + 0x18) + 0x6c) =
         *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132dcc;
LAB_100133054:
    *(undefined4 *)(*(long *)(this + 0x18) + 0x70) =
         *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132dd4;
LAB_100133080:
    *(undefined4 *)(*(long *)(this + 0x18) + 200) =
         *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132ddc;
LAB_1001330ac:
    *(undefined4 *)(*(long *)(this + 0x18) + 0x74) =
         *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132de4;
LAB_1001330d8:
    *(undefined4 *)(*(long *)(this + 0x18) + 0x78) =
         *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132dec;
LAB_100133104:
    *(undefined4 *)(*(long *)(this + 0x18) + 0xcc) =
         *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132df4;
LAB_100133130:
    *(undefined4 *)(*(long *)(this + 0x18) + 0xd0) =
         *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132dfc;
LAB_10013315c:
    *(undefined4 *)(*(long *)(this + 0x18) + 0xd4) =
         *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar2 < uVar3) goto LAB_100132e04;
LAB_100133188:
    *(undefined4 *)(*(long *)(this + 0x18) + 0xd8) =
         *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar1 = lVar4 + 4;
    *(long *)(param_1 + 0x18) = lVar1;
    uVar2 = *(ulong *)(param_1 + 0x28);
    uVar3 = lVar4 + 8;
    if (uVar3 <= uVar2) goto LAB_1001331b4;
  }
  if (uVar2 < uVar3) {
    return;
  }
LAB_1001331e0:
  *(undefined4 *)(*(long *)(this + 0x18) + 0xdc) =
       *(undefined4 *)(*(long *)(param_1 + 0x10) + lVar1);
  *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
  return;
}



// ==== LoadFromCharacterListPacket @ 100131f50 ====

/* Player::LoadFromCharacterListPacket(INetPacket&) */

void Player::LoadFromCharacterListPacket(INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  void *pvVar3;
  INetPacket *in_x1;
  ulong uVar4;
  ulong uVar5;
  ulong uVar6;
  uint uVar7;
  ulong uVar8;
  long lVar9;
  ulong uVar10;
  ulong uVar11;
  undefined4 in_s0;
  undefined4 extraout_s0;
  undefined4 in_s1;
  undefined4 in_s2;
  undefined4 local_4c;
  undefined4 uStack_48;
  undefined4 local_44;
  
  uVar4 = *(long *)(in_x1 + 0x18) + 2;
  if (*(ulong *)(in_x1 + 0x28) < uVar4) {
    uVar7 = 0;
    if (-1 < (char)param_1[0x1ef]) goto LAB_100131f90;
LAB_100131fb0:
    **(undefined1 **)(param_1 + 0x1d8) = 0;
    *(undefined8 *)(param_1 + 0x1e0) = 0;
  }
  else {
    uVar7 = (uint)*(ushort *)(*(long *)(in_x1 + 0x10) + *(long *)(in_x1 + 0x18));
    *(ulong *)(in_x1 + 0x18) = uVar4;
    if ((char)param_1[0x1ef] < '\0') goto LAB_100131fb0;
LAB_100131f90:
    param_1[0x1d8] = (INetPacket)0x0;
    param_1[0x1ef] = (INetPacket)0x0;
  }
  uVar4 = *(ulong *)(in_x1 + 0x18);
  uVar6 = *(ulong *)(in_x1 + 0x28);
  if ((uVar7 != 0) && (uVar11 = (ulong)uVar7, uVar11 <= uVar6 - uVar4)) {
    if ((char)param_1[0x1ef] < '\0') {
      **(undefined1 **)(param_1 + 0x1d8) = 0;
      *(undefined8 *)(param_1 + 0x1e0) = 0;
    }
    else {
      param_1[0x1d8] = (INetPacket)0x0;
      param_1[0x1ef] = (INetPacket)0x0;
    }
    pvVar3 = operator_new__(uVar11);
    uVar4 = *(long *)(in_x1 + 0x18) + uVar11;
    if (uVar4 <= *(ulong *)(in_x1 + 0x28)) {
      _memcpy(pvVar3,(void *)(*(long *)(in_x1 + 0x10) + *(long *)(in_x1 + 0x18)),uVar11);
      *(ulong *)(in_x1 + 0x18) = uVar4;
    }
    std::string::append((char *)(param_1 + 0x1d8),(ulong)pvVar3);
    operator_delete__(pvVar3);
    uVar4 = *(ulong *)(in_x1 + 0x18);
    uVar6 = *(ulong *)(in_x1 + 0x28);
    in_s0 = extraout_s0;
  }
  uVar11 = uVar4 + 4;
  if (uVar6 < uVar11) {
    if (uVar6 < uVar11) goto LAB_100132064;
LAB_10013210c:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0xc) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar4 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar4;
    uVar6 = *(ulong *)(in_x1 + 0x28);
    uVar11 = lVar9 + 8;
    if (uVar11 <= uVar6) goto LAB_100132138;
LAB_10013206c:
    if (uVar6 < uVar11) goto LAB_100132074;
LAB_100132164:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0x84) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar4 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar4;
    uVar6 = *(ulong *)(in_x1 + 0x28);
    uVar11 = lVar9 + 8;
    if (uVar11 <= uVar6) goto LAB_100132190;
LAB_10013207c:
    if (uVar6 < uVar11) goto LAB_100132084;
LAB_1001321bc:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0x88) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar4 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar4;
    uVar6 = *(ulong *)(in_x1 + 0x28);
    uVar11 = lVar9 + 8;
    if (uVar11 <= uVar6) goto LAB_1001321e8;
LAB_10013208c:
    if (uVar6 < uVar11) goto LAB_100132094;
LAB_100132214:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0x90) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar4 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar4;
    uVar6 = *(ulong *)(in_x1 + 0x28);
    uVar11 = lVar9 + 8;
    if (uVar11 <= uVar6) goto LAB_100132240;
LAB_10013209c:
    if (uVar6 < uVar11) goto LAB_1001320a4;
LAB_10013226c:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0x13c) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar4 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar4;
    uVar6 = *(ulong *)(in_x1 + 0x28);
    uVar11 = lVar9 + 8;
    if (uVar11 <= uVar6) goto LAB_100132298;
LAB_1001320ac:
    if (uVar6 < uVar11) goto LAB_1001320b4;
LAB_1001322c0:
    in_s0 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
    *(ulong *)(in_x1 + 0x18) = uVar11;
    uVar5 = uVar11 + 4;
    uVar4 = uVar11;
    uVar8 = uVar11;
    if (uVar6 < uVar5) goto LAB_1001322d8;
LAB_1001320c4:
    uVar4 = uVar5;
    in_s1 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar8);
    *(ulong *)(in_x1 + 0x18) = uVar4;
    uVar5 = uVar4 + 4;
    if (uVar5 <= uVar6) {
LAB_1001322e8:
      in_s2 = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
      *(ulong *)(in_x1 + 0x18) = uVar5;
    }
  }
  else {
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0x10) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar4 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar4;
    uVar6 = *(ulong *)(in_x1 + 0x28);
    uVar11 = lVar9 + 8;
    if (uVar11 <= uVar6) goto LAB_10013210c;
LAB_100132064:
    if (uVar6 < uVar11) goto LAB_10013206c;
LAB_100132138:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0x14) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar4 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar4;
    uVar6 = *(ulong *)(in_x1 + 0x28);
    uVar11 = lVar9 + 8;
    if (uVar11 <= uVar6) goto LAB_100132164;
LAB_100132074:
    if (uVar6 < uVar11) goto LAB_10013207c;
LAB_100132190:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0x18) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar4 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar4;
    uVar6 = *(ulong *)(in_x1 + 0x28);
    uVar11 = lVar9 + 8;
    if (uVar11 <= uVar6) goto LAB_1001321bc;
LAB_100132084:
    if (uVar6 < uVar11) goto LAB_10013208c;
LAB_1001321e8:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0x8c) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar4 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar4;
    uVar6 = *(ulong *)(in_x1 + 0x28);
    uVar11 = lVar9 + 8;
    if (uVar11 <= uVar6) goto LAB_100132214;
LAB_100132094:
    if (uVar6 < uVar11) goto LAB_10013209c;
LAB_100132240:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0x94) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar4 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar4;
    uVar6 = *(ulong *)(in_x1 + 0x28);
    uVar11 = lVar9 + 8;
    if (uVar11 <= uVar6) goto LAB_10013226c;
LAB_1001320a4:
    if (uVar6 < uVar11) goto LAB_1001320ac;
LAB_100132298:
    *(undefined4 *)(param_1 + 0x1c4) = *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar4 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar4;
    uVar6 = *(ulong *)(in_x1 + 0x28);
    uVar11 = lVar9 + 8;
    if (uVar11 <= uVar6) goto LAB_1001322c0;
LAB_1001320b4:
    uVar8 = uVar4;
    uVar5 = uVar11;
    if (uVar11 <= uVar6) goto LAB_1001320c4;
LAB_1001322d8:
    if (uVar5 <= uVar6) goto LAB_1001322e8;
  }
  local_4c = in_s0;
  uStack_48 = in_s1;
  local_44 = in_s2;
  (**(code **)(*(long *)param_1 + 0x68))(param_1,&local_4c);
  uVar4 = *(ulong *)(in_x1 + 0x18);
  uVar6 = uVar4 + 4;
  uVar11 = *(ulong *)(in_x1 + 0x28);
  if (uVar11 < uVar6) {
    if (uVar11 < uVar6) goto LAB_10013232c;
LAB_10013237c:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0xe8) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar4 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar4;
    uVar11 = *(ulong *)(in_x1 + 0x28);
    uVar6 = lVar9 + 8;
    if (uVar6 <= uVar11) goto LAB_1001323a8;
LAB_100132334:
    uVar5 = uVar6;
    if (uVar11 < uVar6) goto LAB_10013233c;
LAB_1001323d4:
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar5 = uVar6 + 4;
    if (uVar5 <= uVar11) goto LAB_1001323e4;
  }
  else {
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0xe4) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar4 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar4;
    uVar11 = *(ulong *)(in_x1 + 0x28);
    uVar6 = lVar9 + 8;
    if (uVar6 <= uVar11) goto LAB_10013237c;
LAB_10013232c:
    if (uVar11 < uVar6) goto LAB_100132334;
LAB_1001323a8:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0x98) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar4);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar4 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar4;
    uVar11 = *(ulong *)(in_x1 + 0x28);
    uVar6 = lVar9 + 8;
    uVar5 = uVar6;
    if (uVar6 <= uVar11) goto LAB_1001323d4;
LAB_10013233c:
    uVar6 = uVar4;
    if (uVar5 <= uVar11) {
LAB_1001323e4:
      *(undefined4 *)(*(long *)(param_1 + 0x18) + 0x9c) =
           *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
      lVar9 = *(long *)(in_x1 + 0x18);
      uVar6 = lVar9 + 4;
      *(ulong *)(in_x1 + 0x18) = uVar6;
      uVar11 = *(ulong *)(in_x1 + 0x28);
      uVar5 = lVar9 + 8;
    }
  }
  if (uVar11 < uVar5) {
    if (uVar11 < uVar5) goto LAB_100132418;
LAB_1001327e4:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0xa4) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar6 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar11 = *(ulong *)(in_x1 + 0x28);
    uVar5 = lVar9 + 8;
    if (uVar5 <= uVar11) goto LAB_100132810;
LAB_100132420:
    if (uVar11 < uVar5) goto LAB_100132428;
LAB_10013283c:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0xac) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar6 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar11 = *(ulong *)(in_x1 + 0x28);
    uVar5 = lVar9 + 8;
    if (uVar5 <= uVar11) goto LAB_100132430;
  }
  else {
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0xa0) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar6 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar11 = *(ulong *)(in_x1 + 0x28);
    uVar5 = lVar9 + 8;
    if (uVar5 <= uVar11) goto LAB_1001327e4;
LAB_100132418:
    if (uVar11 < uVar5) goto LAB_100132420;
LAB_100132810:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0xa8) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar6 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar11 = *(ulong *)(in_x1 + 0x28);
    uVar5 = lVar9 + 8;
    if (uVar5 <= uVar11) goto LAB_10013283c;
LAB_100132428:
    if (uVar5 <= uVar11) {
LAB_100132430:
      *(undefined4 *)(*(long *)(param_1 + 0x18) + 0xb0) =
           *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
      lVar9 = *(long *)(in_x1 + 0x18);
      uVar6 = lVar9 + 4;
      *(ulong *)(in_x1 + 0x18) = uVar6;
      uVar11 = *(ulong *)(in_x1 + 0x28);
      uVar5 = lVar9 + 8;
    }
  }
  uVar4 = uVar5;
  uVar8 = uVar5 + 4;
  if (uVar11 < uVar5) {
    uVar4 = uVar6;
    uVar8 = uVar5;
  }
  uVar6 = uVar8;
  uVar1 = uVar8 + 4;
  if (uVar11 < uVar8) {
    uVar6 = uVar4;
    uVar1 = uVar8;
  }
  uVar4 = uVar1;
  uVar2 = uVar1 + 4;
  if (uVar11 < uVar1) {
    uVar4 = uVar6;
    uVar2 = uVar1;
  }
  uVar6 = uVar2;
  uVar10 = uVar2 + 4;
  if (uVar11 < uVar2) {
    uVar6 = uVar4;
    uVar10 = uVar2;
  }
  if ((((uVar11 < uVar5) && (uVar11 < uVar8)) && (uVar11 < uVar1)) && (uVar11 < uVar2)) {
    if (uVar11 < uVar10) goto LAB_1001324bc;
LAB_100132538:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0xb4) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar6 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar11 = *(ulong *)(in_x1 + 0x28);
    uVar10 = lVar9 + 8;
    if (uVar10 <= uVar11) goto LAB_100132564;
LAB_1001324c4:
    if (uVar11 < uVar10) goto LAB_1001324cc;
LAB_100132590:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0xc0) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar6 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar11 = *(ulong *)(in_x1 + 0x28);
    uVar10 = lVar9 + 8;
    if (uVar10 <= uVar11) goto LAB_1001325bc;
LAB_1001324d4:
    if (uVar11 < uVar10) goto LAB_1001324dc;
LAB_1001325e8:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0xcc) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar6 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar11 = *(ulong *)(in_x1 + 0x28);
    uVar10 = lVar9 + 8;
    if (uVar10 <= uVar11) goto LAB_100132614;
LAB_1001324e4:
    if (uVar11 < uVar10) goto LAB_1001324ec;
LAB_100132640:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0xd4) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar6 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar11 = *(ulong *)(in_x1 + 0x28);
    uVar10 = lVar9 + 8;
    if (uVar10 <= uVar11) goto LAB_10013266c;
LAB_1001324f4:
    if (uVar11 < uVar10) goto LAB_1001324fc;
LAB_100132698:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 100) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar6 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar11 = *(ulong *)(in_x1 + 0x28);
    uVar10 = lVar9 + 8;
    if (uVar10 <= uVar11) goto LAB_1001326c4;
LAB_100132504:
    if (uVar11 < uVar10) goto LAB_10013250c;
LAB_1001326f0:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0x6c) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar6 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar11 = *(ulong *)(in_x1 + 0x28);
    uVar10 = lVar9 + 8;
    if (uVar10 <= uVar11) goto LAB_10013271c;
LAB_100132514:
    if (uVar11 < uVar10) goto LAB_10013251c;
LAB_100132748:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0xec) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar6 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar11 = *(ulong *)(in_x1 + 0x28);
    uVar10 = lVar9 + 8;
    if (uVar11 < uVar10) goto LAB_10013278c;
  }
  else {
    *(ulong *)(in_x1 + 0x18) = uVar6;
    if (uVar10 <= uVar11) goto LAB_100132538;
LAB_1001324bc:
    if (uVar11 < uVar10) goto LAB_1001324c4;
LAB_100132564:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0xb8) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar6 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar11 = *(ulong *)(in_x1 + 0x28);
    uVar10 = lVar9 + 8;
    if (uVar10 <= uVar11) goto LAB_100132590;
LAB_1001324cc:
    if (uVar11 < uVar10) goto LAB_1001324d4;
LAB_1001325bc:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 200) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar6 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar11 = *(ulong *)(in_x1 + 0x28);
    uVar10 = lVar9 + 8;
    if (uVar10 <= uVar11) goto LAB_1001325e8;
LAB_1001324dc:
    if (uVar11 < uVar10) goto LAB_1001324e4;
LAB_100132614:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0xd0) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar6 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar11 = *(ulong *)(in_x1 + 0x28);
    uVar10 = lVar9 + 8;
    if (uVar10 <= uVar11) goto LAB_100132640;
LAB_1001324ec:
    if (uVar11 < uVar10) goto LAB_1001324f4;
LAB_10013266c:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0xd8) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar6 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar11 = *(ulong *)(in_x1 + 0x28);
    uVar10 = lVar9 + 8;
    if (uVar10 <= uVar11) goto LAB_100132698;
LAB_1001324fc:
    if (uVar11 < uVar10) goto LAB_100132504;
LAB_1001326c4:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0x68) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar6 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar11 = *(ulong *)(in_x1 + 0x28);
    uVar10 = lVar9 + 8;
    if (uVar10 <= uVar11) goto LAB_1001326f0;
LAB_10013250c:
    if (uVar11 < uVar10) goto LAB_100132514;
LAB_10013271c:
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0x70) =
         *(undefined4 *)(*(long *)(in_x1 + 0x10) + uVar6);
    lVar9 = *(long *)(in_x1 + 0x18);
    uVar6 = lVar9 + 4;
    *(ulong *)(in_x1 + 0x18) = uVar6;
    uVar11 = *(ulong *)(in_x1 + 0x28);
    uVar10 = lVar9 + 8;
    if (uVar10 <= uVar11) goto LAB_100132748;
LAB_10013251c:
    if (uVar11 < uVar10) goto LAB_10013278c;
  }
  uVar7 = *(uint *)(*(long *)(in_x1 + 0x10) + uVar6);
  *(ulong *)(in_x1 + 0x18) = uVar10;
  uVar6 = uVar10;
  if ((uVar7 & 1) != 0) {
    *(undefined4 *)(*(long *)(param_1 + 0x18) + 0x98) = 0;
  }
LAB_10013278c:
  if (uVar11 != uVar6) {
    LoadFromVipInfoPacket((Player *)param_1,in_x1);
  }
  return;
}



// ==== LoadAndAddAura @ 10014fddc ====

/* Unit::LoadAndAddAura(INetPacket&) */

void __thiscall Unit::LoadAndAddAura(Unit *this,INetPacket *param_1)

{
  ulong uVar1;
  int iVar2;
  ulong uVar3;
  ulong uVar4;
  ulong uVar5;
  ulonglong uVar6;
  ulonglong unaff_x21;
  uint unaff_w22;
  uint unaff_w23;
  int unaff_w24;
  uint unaff_w25;
  uint unaff_w26;
  byte bVar7;
  
  uVar6 = *(ulonglong *)(this + 8);
  uVar4 = *(ulong *)(param_1 + 0x18);
  uVar5 = uVar4 + 8;
  uVar3 = *(ulong *)(param_1 + 0x28);
  if (uVar5 <= uVar3) {
    unaff_x21 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar5;
    uVar4 = uVar5;
  }
  uVar5 = uVar4 + 4;
  if (uVar5 <= uVar3) {
    unaff_w22 = *(uint *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar5;
    uVar1 = uVar4 + 8;
    uVar4 = uVar5;
    uVar5 = uVar1;
  }
  uVar1 = uVar5;
  if (uVar5 <= uVar3) {
    unaff_w23 = *(uint *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar5;
    uVar1 = uVar5 + 4;
    uVar4 = uVar5;
  }
  if (uVar1 <= uVar3) {
    unaff_w24 = *(int *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar4 = uVar1;
    uVar1 = uVar1 + 4;
  }
  if (uVar1 <= uVar3) {
    unaff_w25 = *(uint *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar4 = uVar1;
  }
  uVar5 = uVar4 + 1;
  if (uVar3 < uVar5) {
    bVar7 = 0;
    uVar5 = uVar4;
  }
  else {
    bVar7 = *(byte *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar5;
  }
  if (uVar5 + 4 <= uVar3) {
    unaff_w26 = *(uint *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar5 + 4;
  }
  iVar2 = System::GetAppTime();
  BuffDataList::addItem
            (*(BuffDataList **)(this + 0x5e8),unaff_x21,unaff_w22,unaff_w23,iVar2 + unaff_w24,
             unaff_w25,unaff_w26,(bool)(bVar7 & 1));
  if (*(long *)(this + 0x80) != 0) {
    SpellEffectMgr::AddAurasEffect
              (*(SpellEffectMgr **)PTR_s_instance_100f7db08,unaff_x21,uVar6,unaff_w23,unaff_w24);
    return;
  }
  return;
}



