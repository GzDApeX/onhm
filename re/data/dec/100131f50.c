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
