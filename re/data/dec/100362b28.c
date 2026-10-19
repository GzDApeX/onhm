// ==== ReceiveMsg @ 100362b28 ====

/* WARNING: Removing unreachable block (ram,0x000100362e60) */
/* WARNING: Removing unreachable block (ram,0x000100362ea8) */
/* WARNING: Type propagation algorithm not settling */
/* IGM::ReceiveMsg(ChatSystem::MessageType, unsigned long long, char const*, unsigned long long,
   char const*, char const*, char const*, int, unsigned int) */

void IGM::ReceiveMsg(IGM *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                    undefined8 param_5,undefined8 param_6,char *******param_7,undefined8 param_8,
                    undefined4 param_9)

{
  char ******ppppppcVar1;
  bool bVar2;
  char *******pppppppcVar3;
  long *plVar4;
  long *plVar5;
  int iVar6;
  ulong uVar7;
  size_t sVar8;
  undefined8 *******pppppppuVar9;
  void *pvVar10;
  ostream *poVar11;
  undefined8 uVar12;
  ulong uVar13;
  long *plVar14;
  uint uVar15;
  long lVar16;
  char *******local_220;
  long lStack_218;
  long local_210;
  undefined8 *******local_200;
  ulong uStack_1f8;
  byte local_1e9;
  uint local_1e4;
  char *******local_1e0;
  long lStack_1d8;
  long local_1d0;
  undefined1 auStack_1c8 [8];
  undefined1 auStack_1c0 [256];
  undefined8 local_c0;
  undefined8 local_b8;
  long *local_b0;
  long *local_a8;
  undefined8 local_a0;
  void *local_98;
  void *local_90;
  undefined8 local_88;
  undefined8 *******local_80;
  size_t sStack_78;
  undefined8 local_70;
  
  uVar7 = HandleShowDistanceResponse(param_1,(char *)param_7);
  if ((uVar7 & 1) != 0) {
    return;
  }
  local_220 = (char *******)0x0;
  lStack_218 = 0;
  local_210 = 0;
  if ((((int)param_2 != 9) || (param_7 == (char *******)0x0)) ||
     (iVar6 = _strncmp((char *)param_7,"LOOTINFO_V2",0xb), iVar6 != 0)) goto LAB_100362ee8;
  sVar8 = _strlen((char *)param_7);
  if (0x7ffffffffffffff6 < sVar8) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (sVar8 < 0x17) {
    local_70 = CONCAT17((char)sVar8,(undefined7)local_70);
    pppppppuVar9 = &local_80;
  }
  else {
    uVar7 = (sVar8 & 0x7ffffffffffffff8) + 8;
    uVar13 = 0x19;
    if (uVar7 != 0x18) {
      uVar13 = uVar7;
    }
    pppppppuVar9 = operator_new(uVar13);
    local_70 = uVar13 | 0x8000000000000000;
    local_80 = pppppppuVar9;
    sStack_78 = sVar8;
  }
  _memcpy(pppppppuVar9,param_7,sVar8);
  *(undefined1 *)((long)pppppppuVar9 + sVar8) = 0;
  uVar15 = (uint)(char)local_70._7_1_;
  sVar8 = sStack_78;
  pppppppuVar9 = local_80;
  if (-1 < (int)uVar15) {
    sVar8 = (ulong)local_70._7_1_;
    pppppppuVar9 = &local_80;
  }
  pvVar10 = _memchr(pppppppuVar9,0xd,sVar8);
  if ((pvVar10 == (void *)0x0) || ((long)pvVar10 - (long)pppppppuVar9 == -1)) {
    local_98 = (void *)0x0;
    local_90 = (void *)0x0;
    local_88 = 0;
    FUN_1003650b8(&local_80,10,&local_98);
    if (local_98 == local_90) {
      bVar2 = false;
    }
    else {
      local_b0 = (long *)0x0;
      local_a8 = (long *)0x0;
      local_a0 = 0;
      FUN_1003650b8(local_98,9,&local_b0);
      plVar4 = local_b0;
      if ((long)local_a8 - (long)local_b0 == 0x78) {
        if (*(char *)((long)local_b0 + 0x17) < '\0') {
          if (local_b0[1] == 0xb) {
            plVar14 = (long *)*local_b0;
            goto LAB_100362cd0;
          }
        }
        else {
          plVar14 = local_b0;
          if (*(char *)((long)local_b0 + 0x17) == '\v') {
LAB_100362cd0:
            if (*plVar14 == 0x4f464e49544f4f4c && *(long *)((long)plVar14 + 3) == 0x32565f4f464e4954
               ) {
              local_c0 = 0;
              local_b8 = 0;
              iVar6 = FUN_10036539c(local_b0 + 3,(long)&local_b8 + 4);
              if (((iVar6 == 0) || (uVar15 = local_b8._4_4_, local_b8._4_4_ == 0)) ||
                 ((iVar6 = FUN_10036539c(plVar4 + 6,&local_b8), iVar6 == 0 ||
                  ((iVar6 = FUN_10036539c(plVar4 + 9,(long)&local_c0 + 4), iVar6 == 0 ||
                   (iVar6 = FUN_10036539c(plVar4 + 0xc,&local_c0), iVar6 == 0))))))
              goto LAB_100362e34;
              FUN_100365450(auStack_1c8);
              poVar11 = (ostream *)FUN_100365d34(auStack_1c8,"Test ",5);
              uVar12 = std::ostream::operator<<(poVar11,uVar15);
              uVar12 = FUN_100365d34(uVar12," time(s).\n",10);
              poVar11 = (ostream *)FUN_100365d34(uVar12,"Money(Max: ",0xb);
              uVar12 = std::ostream::operator<<(poVar11,(uint)local_b8);
              poVar11 = (ostream *)FUN_100365d34(uVar12," Min: ",6);
              uVar12 = std::ostream::operator<<(poVar11,local_c0._4_4_);
              poVar11 = (ostream *)FUN_100365d34(uVar12," Ave: ",6);
              uVar12 = std::ostream::operator<<(poVar11,(uint)local_c0);
              FUN_100365d34(uVar12,")\nItem:",7);
              if (1 < (ulong)(((long)local_90 - (long)local_98 >> 3) * -0x5555555555555555)) {
                uVar7 = 1;
                lVar16 = 0x18;
                do {
                  local_1e0 = (char *******)0x0;
                  lStack_1d8 = 0;
                  local_1d0 = 0;
                  FUN_1003650b8((long)local_98 + lVar16,9,&local_1e0);
                  local_1e4 = 0;
                  if ((((lStack_1d8 - (long)local_1e0 != 0x78) ||
                       (uVar13 = FUN_10007e9b0(local_1e0,"ITEM"), pppppppcVar3 = local_1e0,
                       (uVar13 & 1) != 0)) ||
                      (iVar6 = FUN_10036539c(local_1e0 + 3,&local_1e4), iVar6 == 0)) ||
                     ((iVar6 = FUN_10036556c(pppppppcVar3 + 6), iVar6 == 0 ||
                      (uVar13 = FUN_1003655d4(pppppppcVar3 + 9), (uVar13 & 1) == 0)))) {
                    FUN_10000f248(&local_1e0);
                    bVar2 = false;
                    goto LAB_100363118;
                  }
                  poVar11 = (ostream *)FUN_100365d34(auStack_1c8,"\n[",2);
                  uVar15 = local_1e4;
                  uVar12 = std::ostream::operator<<(poVar11,local_1e4);
                  uVar12 = FUN_100365d34(uVar12,"] ",2);
                  FUN_1003658ac(&local_200,uVar15,local_1e0 + 0xc);
                  uVar13 = uStack_1f8;
                  pppppppuVar9 = local_200;
                  if (-1 < (char)local_1e9) {
                    uVar13 = (ulong)local_1e9;
                    pppppppuVar9 = &local_200;
                  }
                  uVar12 = FUN_100365d34(uVar12,pppppppuVar9,uVar13);
                  uVar12 = FUN_100365d34(uVar12,"  ",2);
                  ppppppcVar1 = local_1e0[7];
                  pppppppcVar3 = (char *******)local_1e0[6];
                  if (-1 < (char)*(byte *)((long)local_1e0 + 0x47)) {
                    ppppppcVar1 = (char ******)(ulong)*(byte *)((long)local_1e0 + 0x47);
                    pppppppcVar3 = local_1e0 + 6;
                  }
                  uVar12 = FUN_100365d34(uVar12,pppppppcVar3,ppppppcVar1);
                  uVar12 = FUN_100365d34(uVar12,"  ",2);
                  ppppppcVar1 = local_1e0[10];
                  pppppppcVar3 = (char *******)local_1e0[9];
                  if (-1 < (char)*(byte *)((long)local_1e0 + 0x5f)) {
                    ppppppcVar1 = (char ******)(ulong)*(byte *)((long)local_1e0 + 0x5f);
                    pppppppcVar3 = local_1e0 + 9;
                  }
                  FUN_100365d34(uVar12,pppppppcVar3,ppppppcVar1);
                  if ((char)local_1e9 < '\0') {
                    operator_delete(local_200);
                  }
                  FUN_10000f248(&local_1e0);
                  uVar7 = uVar7 + 1;
                  lVar16 = lVar16 + 0x18;
                } while (uVar7 < (ulong)(((long)local_90 - (long)local_98 >> 3) *
                                        -0x5555555555555555));
              }
              FUN_10036604c(&local_1e0,auStack_1c0);
              lStack_218 = lStack_1d8;
              local_220 = local_1e0;
              local_210 = local_1d0;
              bVar2 = true;
LAB_100363118:
              FUN_100365afc(auStack_1c8);
              plVar4 = local_b0;
              goto joined_r0x000100362e34;
            }
          }
        }
        bVar2 = false;
        plVar14 = local_a8;
        plVar5 = local_b0;
      }
      else {
LAB_100362e34:
        bVar2 = false;
joined_r0x000100362e34:
        plVar14 = local_a8;
        plVar5 = plVar4;
        if (plVar4 == (long *)0x0) goto LAB_100362e7c;
      }
      for (; local_a8 = plVar5, local_a8 != plVar14; plVar14 = plVar14 + -3) {
        plVar4 = local_b0;
        plVar5 = local_a8;
      }
      operator_delete(plVar4);
    }
LAB_100362e7c:
    if (local_98 != (void *)0x0) {
      for (; local_98 != local_90; local_90 = (void *)((long)local_90 + -0x18)) {
      }
      local_90 = local_98;
      operator_delete(local_98);
    }
    uVar15 = (uint)local_70._7_1_;
  }
  else {
    bVar2 = false;
  }
  if ((uVar15 >> 7 & 1) != 0) {
    operator_delete(local_80);
  }
  if ((bVar2) && (param_7 = local_220, -1 < local_210)) {
    param_7 = (char *******)&local_220;
  }
LAB_100362ee8:
  if (*(long *)(param_1 + 0x290) != 0) {
    DlgChatText::ReceiveMsg
              (*(long *)(param_1 + 0x290),param_2,param_3,param_4,param_5,param_6,param_7,param_8,
               param_9);
  }
  if (*(long *)(param_1 + 0x568) != 0) {
    DlgLottoBroadcast::ReceiveMsg
              (*(long *)(param_1 + 0x568),param_2,param_3,param_4,param_5,param_6,param_7,param_8,
               param_9);
  }
  if (local_210 < 0) {
    operator_delete(local_220);
  }
  return;
}
