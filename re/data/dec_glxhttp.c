// ==== OnDataRecv @ 1007a2100 ====

/* XPlayerLib::GLXHttp::OnDataRecv(XPlayerLib::EventDispatcher&, XPlayerLib::GLXEvent&) */

void __thiscall
XPlayerLib::GLXHttp::OnDataRecv(GLXHttp *this,EventDispatcher *param_1,GLXEvent *param_2)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = GLXProxyEventReceiveData::GetData((GLXProxyEventReceiveData *)param_2);
  GLXProxyEventReceiveData::GetSize((GLXProxyEventReceiveData *)param_2);
  iVar2 = GLXHttpProtocol::ParseRecvedData((uchar *)(this + 0x20),uVar1);
  if (iVar2 != 0) {
    *(undefined4 *)(this + 0xbc) = 3;
    std::string::assign((char *)(this + 0xc0));
    this[0xb8] = (GLXHttp)0x0;
  }
  return;
}



// ==== OnSocketIoError @ 1007a216c ====

/* XPlayerLib::GLXHttp::OnSocketIoError(XPlayerLib::EventDispatcher&, XPlayerLib::GLXEvent&) */

void __thiscall
XPlayerLib::GLXHttp::OnSocketIoError(GLXHttp *this,EventDispatcher *param_1,GLXEvent *param_2)

{
  void *local_78;
  undefined2 local_70;
  char local_61;
  undefined **local_60;
  undefined4 local_58;
  GLXEvent *local_50;
  void *local_48;
  undefined8 local_40;
  long lStack_38;
  
  std::string::assign((char *)(this + 0xc0));
  if (((byte)this[0x74] & 1) == 0) {
    *(undefined4 *)(this + 0xbc) = 0;
    local_58 = 1;
    local_50 = (GLXEvent *)0x0;
    local_48 = (void *)0x0;
    local_60 = &PTR_FUN_100eeac50;
    local_40 = 0;
    lStack_38 = 0;
    local_61 = '\t';
    local_70 = 0x2e;
    local_78 = (void *)s_IO_error__100cbbe5c._0_8_;
    std::string::operator=((string *)&local_48,(string *)&local_78);
    if (local_61 < '\0') {
      operator_delete(local_78);
    }
    local_50 = param_2;
    FUN_100792bd8(this,&local_60);
    local_60 = &PTR_FUN_100eeac50;
    if (lStack_38 < 0) {
      operator_delete(local_48);
    }
  }
  return;
}



// ==== OnDisconnect @ 1007a227c ====

/* XPlayerLib::GLXHttp::OnDisconnect(XPlayerLib::EventDispatcher&, XPlayerLib::GLXEvent&) */

void __thiscall
XPlayerLib::GLXHttp::OnDisconnect(GLXHttp *this,EventDispatcher *param_1,GLXEvent *param_2)

{
  void *local_80;
  char acStack_78 [8];
  undefined2 local_70;
  undefined1 local_6e;
  char local_69;
  undefined **local_60;
  undefined4 local_58;
  GLXEvent *local_50;
  void *local_48;
  undefined8 local_40;
  long lStack_38;
  
  std::string::assign((char *)(this + 0xc0));
  if (((byte)this[0x6c] & 1) == 0) {
    GLXHttpProtocol::ParseChunkedContent((GLXHttpProtocol *)(this + 0x20));
    *(undefined4 *)(this + 0xbc) = 3;
    this[0xb8] = (GLXHttp)0x0;
  }
  else if (((byte)this[0x74] & 1) == 0) {
    local_58 = 1;
    local_50 = (GLXEvent *)0x0;
    local_48 = (void *)0x0;
    local_60 = &PTR_FUN_100eeac50;
    local_40 = 0;
    lStack_38 = 0;
    local_69 = '\x12';
    local_70 = 0x2e74;
    acStack_78[0] = s_Remote_disconnect__100cbbe66[8];
    acStack_78[1] = s_Remote_disconnect__100cbbe66[9];
    acStack_78[2] = s_Remote_disconnect__100cbbe66[10];
    acStack_78[3] = s_Remote_disconnect__100cbbe66[0xb];
    acStack_78[4] = s_Remote_disconnect__100cbbe66[0xc];
    acStack_78[5] = s_Remote_disconnect__100cbbe66[0xd];
    acStack_78[6] = s_Remote_disconnect__100cbbe66[0xe];
    acStack_78[7] = s_Remote_disconnect__100cbbe66[0xf];
    local_80 = (void *)s_Remote_disconnect__100cbbe66._0_8_;
    local_6e = 0;
    std::string::operator=((string *)&local_48,(string *)&local_80);
    if (local_69 < '\0') {
      operator_delete(local_80);
    }
    local_50 = param_2;
    FUN_100792bd8(this,&local_60);
    local_60 = &PTR_FUN_100eeac50;
    if (lStack_38 < 0) {
      operator_delete(local_48);
    }
  }
  return;
}



// ==== Update @ 1007a2844 ====

/* WARNING: Removing unreachable block (ram,0x0001007a2a30) */
/* WARNING: Removing unreachable block (ram,0x0001007a2a0c) */
/* WARNING: Removing unreachable block (ram,0x0001007a2a4c) */
/* XPlayerLib::GLXHttp::Update() */

void __thiscall XPlayerLib::GLXHttp::Update(GLXHttp *this)

{
  undefined8 *****pppppuVar1;
  long lVar2;
  undefined8 uVar3;
  void *pvVar4;
  GLXHttp *pGVar5;
  uint uVar6;
  undefined8 ****local_118;
  undefined8 ****local_110;
  long local_108;
  undefined8 ****local_100;
  undefined8 uStack_f8;
  long local_f0;
  undefined **local_e8;
  undefined4 local_e0;
  undefined8 local_d8;
  void *local_d0;
  undefined8 local_c8;
  long lStack_c0;
  void *local_b8 [2];
  char local_a1;
  undefined8 ****local_a0;
  undefined8 ****local_98;
  long local_90;
  int local_88;
  undefined8 local_80;
  ulong uStack_78;
  undefined8 local_70;
  char local_60;
  undefined7 uStack_5f;
  ulong uStack_58;
  undefined7 local_50;
  byte bStack_49;
  undefined8 ****local_48;
  undefined2 local_40;
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar2 = XP_API_GET_TIME();
  if (*(int *)(this + 0xf8) != *(int *)(this + 0xbc)) {
    *(undefined4 *)(this + 0xf8) = *(undefined4 *)(this + 0xbc);
  }
  if (*(long **)(this + 0xb0) != (long *)0x0) {
    (**(code **)(**(long **)(this + 0xb0) + 0x28))();
  }
  if (this[0xb8] == (GLXHttp)0x1) {
    if (999 < (ulong)(lVar2 - *(long *)(this + 0xf0))) {
      *(long *)(this + 0xf0) = lVar2;
    }
    lVar2 = XP_API_GET_TIME();
    if ((ulong)(lVar2 - *(long *)(this + 0xd8)) < 0x7531) goto LAB_1007a2c94;
    this[0x74] = (GLXHttp)0x0;
    *(undefined4 *)(this + 0xbc) = 5;
    (**(code **)(**(long **)(this + 0xb0) + 0x20))();
    if (*(long **)(this + 0xb0) != (long *)0x0) {
      (**(code **)(**(long **)(this + 0xb0) + 8))();
      *(undefined8 *)(this + 0xb0) = 0;
    }
    local_e0 = 2;
    local_d8 = 0;
    local_d0 = (void *)0x0;
    local_e8 = &PTR_FUN_100eeabc8;
    local_c8 = 0;
    lStack_c0 = 0;
    bStack_49 = 0;
    local_60 = '\0';
    std::string::append(&local_60);
    local_80 = CONCAT71(uStack_5f,local_60);
    uStack_78 = uStack_58;
    local_70 = CONCAT17(bStack_49,local_50);
    std::string::operator=((string *)&local_d0,(string *)&local_80);
    FUN_100792bd8(this,&local_e8);
    local_e8 = &PTR_FUN_100eeabc8;
    pvVar4 = local_d0;
    if (-1 < lStack_c0) goto LAB_1007a2c94;
  }
  else {
    if (*(int *)(this + 0xbc) == 1) {
      if ((char)this[0xd7] < '\0') {
        if (*(long *)(this + 200) == 0) goto LAB_1007a2c94;
        this[0xb8] = (GLXHttp)0x1;
        *(undefined4 *)(this + 0xbc) = 2;
        pGVar5 = *(GLXHttp **)(this + 0xc0);
      }
      else {
        if (this[0xd7] == (GLXHttp)0x0) goto LAB_1007a2c94;
        pGVar5 = this + 0xc0;
        this[0xb8] = (GLXHttp)0x1;
        *(undefined4 *)(this + 0xbc) = 2;
      }
      (**(code **)(**(long **)(this + 0xb0) + 0x18))(*(long **)(this + 0xb0),pGVar5);
      uVar3 = XP_API_GET_TIME();
      *(undefined8 *)(this + 0xd8) = uVar3;
      goto LAB_1007a2c94;
    }
    if (*(int *)(this + 0xbc) != 3) goto LAB_1007a2c94;
    GLXHttpProtocol::GetHeader((char *)(this + 0x20));
    uVar6 = (uint)(char)bStack_49;
    if (-1 < (int)uVar6) {
      uStack_58 = (ulong)bStack_49;
    }
    if (uStack_58 != 0) {
      FUN_1007a2f34(&local_e8);
      local_88 = _atoi(&local_60);
      if ((char)this[0x8f] < '\0') {
        FUN_10000f614(&local_100,*(undefined8 *)(this + 0x78),*(undefined8 *)(this + 0x80));
      }
      else {
        uStack_f8 = *(undefined8 *)(this + 0x80);
        local_100 = *(undefined8 *****)(this + 0x78);
        local_f0 = *(long *)(this + 0x88);
      }
      if (*(int *)(this + 0x90) != 0x50) {
        std::string::append((char *)&local_100);
        local_40 = 0;
        local_48 = (undefined8 *****)0x0;
        XP_API_ITOA(*(int *)(this + 0x90),(char *)&local_48,10);
        std::string::append((char *)&local_100);
      }
      pGVar5 = *(GLXHttp **)(this + 0x98);
      if (-1 < (char)this[0xaf]) {
        pGVar5 = this + 0x98;
      }
      std::string::append((char *)&local_100,(ulong)pGVar5);
      std::string::operator=((string *)local_b8,(string *)&local_100);
      std::string::operator=((string *)&local_d0,(string *)(this + 0x50));
      local_110 = (undefined8 *****)0x0;
      local_108 = 0;
      local_118 = &local_110;
      if (*(long *)(this + 0x30) != 0) {
        local_110 = (undefined8 ****)
                    FUN_100080870(&local_118,*(undefined8 *)(this + 0x28),&local_118);
        local_110[2] = &local_110;
        pppppuVar1 = (undefined8 *****)local_110;
        do {
          local_118 = pppppuVar1;
          pppppuVar1 = (undefined8 *****)*local_118;
        } while ((undefined8 *****)*local_118 != (undefined8 *****)0x0);
        local_108 = *(long *)(this + 0x30);
      }
      if (local_90 == 0) {
        local_98 = (undefined8 ****)FUN_100080870(&local_a0,local_110,&local_a0);
        local_a0 = &local_98;
        if ((undefined8 *****)local_98 != (undefined8 *****)0x0) {
          local_98[2] = local_a0;
          goto joined_r0x0001007a2bd8;
        }
      }
      else {
        local_98 = (undefined8 ****)FUN_1000806f8(&local_a0,local_98,local_110,&local_a0);
joined_r0x0001007a2bd8:
        pppppuVar1 = (undefined8 *****)local_98;
        if ((undefined8 *****)local_98 == (undefined8 *****)0x0) {
          local_a0 = &local_98;
        }
        else {
          do {
            local_a0 = pppppuVar1;
            pppppuVar1 = (undefined8 *****)*local_a0;
          } while ((undefined8 *****)*local_a0 != (undefined8 *****)0x0);
        }
      }
      local_90 = local_108;
      local_48 = &local_110;
      FUN_1000807f0(&local_48,local_110);
      FUN_100792bd8(this,&local_e8);
      if (this[0x74] == (GLXHttp)0x1) {
        (**(code **)(**(long **)(this + 0xb0) + 0x20))();
      }
      else {
        *(undefined4 *)(this + 0xbc) = 1;
      }
      if (local_f0 < 0) {
        operator_delete(local_100);
      }
      local_e8 = &PTR_FUN_100eeac18;
      local_100 = &local_98;
      FUN_1000807f0(&local_100,local_98);
      if (local_a1 < '\0') {
        operator_delete(local_b8[0]);
      }
      if (lStack_c0 < 0) {
        operator_delete(local_d0);
      }
      uVar6 = (uint)bStack_49;
    }
    if ((uVar6 >> 7 & 1) == 0) goto LAB_1007a2c94;
    pvVar4 = (void *)CONCAT71(uStack_5f,local_60);
  }
  operator_delete(pvVar4);
LAB_1007a2c94:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ==== ParseRecvedData @ 1007b1470 ====

/* WARNING: Removing unreachable block (ram,0x0001007b1b5c) */
/* WARNING: Removing unreachable block (ram,0x0001007b1940) */
/* WARNING: Removing unreachable block (ram,0x0001007b1bb0) */
/* WARNING: Type propagation algorithm not settling */
/* XPlayerLib::GLXHttpProtocol::ParseRecvedData(unsigned char const*, unsigned int) */

undefined8 XPlayerLib::GLXHttpProtocol::ParseRecvedData(uchar *param_1,uint param_2)

{
  ulong uVar1;
  int *piVar2;
  size_t sVar3;
  ulong uVar4;
  byte bVar5;
  char cVar6;
  char *******pppppppcVar7;
  bool bVar8;
  __darwin_ct_rune_t _Var9;
  int iVar10;
  uchar *puVar11;
  int *piVar12;
  uchar **ppuVar13;
  int in_w2;
  string *in_x3;
  long lVar14;
  ulong uVar15;
  char *******pppppppcVar16;
  uchar *puVar17;
  ulong uVar18;
  char *******pppppppcVar19;
  uchar *puVar20;
  char *pcVar21;
  char *pcVar22;
  char *pcVar23;
  uchar *local_100;
  ulong uStack_f8;
  undefined8 local_f0;
  void *local_e8;
  undefined8 uStack_e0;
  long local_d8;
  uchar *local_d0;
  long local_c8;
  char local_b9;
  char *local_b8;
  char *local_b0;
  char ******local_a0;
  char ******ppppppcStack_98;
  char ******local_90;
  char *******local_88 [2];
  byte local_71;
  uchar *local_70 [2];
  
  ppuVar13 = &local_100;
  if (in_w2 == 0) {
    return 0;
  }
  puVar17 = param_1 + 0x30;
  std::string::append((char *)puVar17,(ulong)param_2);
  iVar10 = *(int *)(param_1 + 0x48);
  if (iVar10 != 0) goto joined_r0x0001007b1cd4;
  lVar14 = (long)(char)param_1[0x47];
  puVar20 = puVar17;
  if (lVar14 < 0) {
    lVar14 = *(long *)(param_1 + 0x38);
    puVar20 = *(uchar **)(param_1 + 0x30);
  }
  if (lVar14 < 4) {
    return 0;
  }
  piVar2 = (int *)(puVar20 + lVar14);
  puVar11 = puVar20;
  while( true ) {
    piVar12 = _memchr(puVar11,0xd,lVar14 - 3);
    if (piVar12 == (int *)0x0) {
      return 0;
    }
    if (*piVar12 == 0xa0d0a0d) break;
    puVar11 = (uchar *)((long)piVar12 + 1);
    lVar14 = (long)piVar2 - (long)puVar11;
    if (lVar14 < 4) {
      return 0;
    }
  }
  if (piVar12 == piVar2) {
    return 0;
  }
  uVar18 = (long)piVar12 - (long)puVar20;
  if (uVar18 == 0xffffffffffffffff) {
    return 0;
  }
  puVar20 = param_1 + 8;
  local_100 = puVar20;
  FUN_1000807f0(&local_100,*(undefined8 *)puVar20);
  param_1[8] = '\0';
  param_1[9] = '\0';
  param_1[10] = '\0';
  param_1[0xb] = '\0';
  param_1[0xc] = '\0';
  param_1[0xd] = '\0';
  param_1[0xe] = '\0';
  param_1[0xf] = '\0';
  param_1[0x10] = '\0';
  param_1[0x11] = '\0';
  param_1[0x12] = '\0';
  param_1[0x13] = '\0';
  param_1[0x14] = '\0';
  param_1[0x15] = '\0';
  param_1[0x16] = '\0';
  param_1[0x17] = '\0';
  *(uchar **)param_1 = puVar20;
  uVar15 = (ulong)(char)param_1[0x47];
  if ((long)uVar15 < 0) {
    puVar17 = *(uchar **)(param_1 + 0x30);
    uVar15 = *(ulong *)(param_1 + 0x38);
  }
  if (uVar18 <= uVar15) {
    uVar15 = uVar18;
  }
  if (0x7ffffffffffffff6 < uVar15) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (uVar15 < 0x17) {
    local_f0 = CONCAT17((char)uVar15,(undefined7)local_f0);
  }
  else {
    uVar18 = (uVar15 & 0x7ffffffffffffff8) + 8;
    uVar1 = 0x19;
    if (uVar18 != 0x18) {
      uVar1 = uVar18;
    }
    ppuVar13 = operator_new(uVar1);
    local_f0 = uVar1 | 0x8000000000000000;
    local_100 = (uchar *)ppuVar13;
    uStack_f8 = uVar15;
  }
  _memmove(ppuVar13,puVar17,uVar15);
  *(uchar *)((long)ppuVar13 + uVar15) = '\0';
  if ((char)param_1[0x2f] < '\0') {
    operator_delete(*(void **)(param_1 + 0x18));
    param_1[0x18] = '\0';
    param_1[0x19] = '\0';
    param_1[0x1a] = '\0';
    param_1[0x1b] = '\0';
    param_1[0x1c] = '\0';
    param_1[0x1d] = '\0';
    param_1[0x1e] = '\0';
    param_1[0x1f] = '\0';
    param_1[0x20] = '\0';
    param_1[0x21] = '\0';
    param_1[0x22] = '\0';
    param_1[0x23] = '\0';
    param_1[0x24] = '\0';
    param_1[0x25] = '\0';
    param_1[0x26] = '\0';
    param_1[0x27] = '\0';
    param_1[0x28] = '\0';
    param_1[0x29] = '\0';
    param_1[0x2a] = '\0';
    param_1[0x2b] = '\0';
    param_1[0x2c] = '\0';
    param_1[0x2d] = '\0';
    param_1[0x2e] = '\0';
    param_1[0x2f] = '\0';
  }
  *(ulong *)(param_1 + 0x20) = uStack_f8;
  *(uchar **)(param_1 + 0x18) = local_100;
  *(ulong *)(param_1 + 0x28) = local_f0;
  local_f0 = CONCAT17(2,(undefined7)local_f0);
  local_100 = (uchar *)CONCAT53(local_100._3_5_,0xa0d);
  local_90 = (char ******)((ulong)local_90 & 0xffffffffffffff);
  local_a0 = (char ******)((ulong)local_a0 & 0xffffffffffffff00);
  StringSplit((GLXHttpProtocol *)(param_1 + 0x18),(string *)&local_100,(string *)&local_a0,in_x3);
  if ((long)local_90 < 0) {
    operator_delete(local_a0);
  }
  if (local_88[1] != local_88[0]) {
    if (*(char *)((long)local_88[0] + 0x17) < '\0') {
      FUN_10000f614(&local_a0,*local_88[0],local_88[0][1]);
    }
    else {
      ppppppcStack_98 = local_88[0][1];
      local_a0 = *local_88[0];
      local_90 = local_88[0][2];
    }
    local_f0 = CONCAT17(1,(undefined7)local_f0);
    local_100 = (uchar *)CONCAT62(local_100._2_6_,0x20);
    local_b9 = '\0';
    local_d0 = (uchar *)((ulong)local_d0 & 0xffffffffffffff00);
    StringSplit((GLXHttpProtocol *)&local_a0,(string *)&local_100,(string *)&local_d0,in_x3);
    if (local_b9 < '\0') {
      operator_delete(local_d0);
    }
    if (2 < (ulong)(((long)local_b0 - (long)local_b8 >> 3) * -0x5555555555555555)) {
      FUN_1007b364c(&local_100,&HTTP_RESPONSE_VER,local_b8);
      local_d0 = param_1;
      FUN_10070be54(&local_d0,&local_100,&local_100);
      if (local_d8 < 0) {
        operator_delete(local_e8);
      }
      if ((long)local_f0 < 0) {
        operator_delete(local_100);
      }
      FUN_1007b364c(&local_100,&HTTP_RESPONSE_CODE,local_b8 + 0x18);
      local_d0 = param_1;
      FUN_10070be54(&local_d0,&local_100,&local_100);
      if (local_d8 < 0) {
        operator_delete(local_e8);
      }
      if ((long)local_f0 < 0) {
        operator_delete(local_100);
      }
      local_b9 = '\0';
      local_d0 = (uchar *)((ulong)local_d0 & 0xffffffffffffff00);
      if (2 < (ulong)(((long)local_b0 - (long)local_b8 >> 3) * -0x5555555555555555)) {
        lVar14 = 0;
        uVar18 = 2;
        do {
          pcVar22 = local_b8 + lVar14 + 0x30;
          pcVar21 = *(char **)pcVar22;
          bVar5 = local_b8[lVar14 + 0x47];
          sVar3 = *(size_t *)(local_b8 + lVar14 + 0x38);
          if (-1 < (char)bVar5) {
            sVar3 = (ulong)bVar5;
          }
          uVar15 = sVar3 + 1;
          if (0x7ffffffffffffff6 < uVar15) {
                    /* WARNING: Subroutine does not return */
            FUN_100009bf0();
          }
          if (uVar15 < 0x17) {
            local_f0 = CONCAT17((char)uVar15,(undefined7)local_f0);
            ppuVar13 = &local_100;
          }
          else {
            uVar1 = (uVar15 & 0x7ffffffffffffff8) + 8;
            uVar4 = 0x19;
            if (uVar1 != 0x18) {
              uVar4 = uVar1;
            }
            local_100 = operator_new(uVar4);
            local_f0 = uVar4 | 0x8000000000000000;
            ppuVar13 = (uchar **)local_100;
            uStack_f8 = uVar15;
          }
          if (-1 < (char)bVar5) {
            pcVar21 = pcVar22;
          }
          _memmove(ppuVar13,pcVar21,sVar3);
          ((uchar *)((long)ppuVar13 + sVar3))[0] = ' ';
          ((uchar *)((long)ppuVar13 + sVar3))[1] = '\0';
          ppuVar13 = (uchar **)local_100;
          if (-1 < (long)local_f0) {
            ppuVar13 = &local_100;
          }
          std::string::append((char *)&local_d0,(ulong)ppuVar13);
          if ((long)local_f0 < 0) {
            operator_delete(local_100);
          }
          uVar18 = uVar18 + 1;
          uVar15 = ((long)local_b0 - (long)local_b8 >> 3) * -0x5555555555555555;
          lVar14 = lVar14 + 0x18;
        } while (uVar18 <= uVar15 && uVar15 - uVar18 != 0);
        if ((long)local_b9 < 0) {
          if (local_c8 != 0) goto LAB_1007b18c0;
        }
        else {
          local_c8 = (long)local_b9;
          if (local_b9 != '\0') {
LAB_1007b18c0:
            std::string::resize((ulong)&local_d0,(char)local_c8 + -1);
          }
        }
      }
      FUN_1007b364c(&local_100,&HTTP_RESPONSE_MSG,&local_d0);
      local_70[0] = param_1;
      FUN_10070be54(local_70,&local_100,&local_100);
      if (local_d8 < 0) {
        operator_delete(local_e8);
      }
      if ((long)local_f0 < 0) {
        operator_delete(local_100);
      }
      if (local_b9 < '\0') {
        operator_delete(local_d0);
      }
    }
    if (local_b8 != (char *)0x0) {
      for (; local_b8 != local_b0; local_b0 = local_b0 + -0x18) {
      }
      local_b0 = local_b8;
      operator_delete(local_b8);
    }
    if ((long)local_90 < 0) {
      operator_delete(local_a0);
    }
  }
  if (1 < (ulong)(((long)local_88[1] - (long)local_88[0] >> 3) * -0x5555555555555555)) {
    uVar18 = 1;
    do {
      pppppppcVar19 = local_88[0] + uVar18 * 3;
      if (*(char *)((long)pppppppcVar19 + 0x17) < '\0') {
        FUN_10000f614(&local_a0,*pppppppcVar19,pppppppcVar19[1]);
      }
      else {
        ppppppcStack_98 = pppppppcVar19[1];
        local_a0 = *pppppppcVar19;
        local_90 = pppppppcVar19[2];
      }
      local_f0 = CONCAT17(1,(undefined7)local_f0);
      local_100 = (uchar *)CONCAT62(local_100._2_6_,0x3a);
      local_b9 = '\0';
      local_d0 = (uchar *)((ulong)local_d0 & 0xffffffffffffff00);
      StringSplit((GLXHttpProtocol *)&local_a0,(string *)&local_100,(string *)&local_d0,in_x3);
      if (local_b9 < '\0') {
        operator_delete(local_d0);
      }
      if ((long)local_b0 - (long)local_b8 == 0x30) {
        while (pcVar21 = (char *)std::string::at((ulong)(local_b8 + 0x18)), *pcVar21 == ' ') {
          std::string::erase((ulong)(local_b8 + 0x18),0);
        }
        cVar6 = local_b8[0x17];
        if ((long)cVar6 < 0) {
          pcVar22 = *(char **)local_b8;
          pcVar21 = pcVar22 + *(long *)(local_b8 + 8);
          if (pcVar22 != pcVar21) goto LAB_1007b1a78;
LAB_1007b1ad0:
          if (((uint)(int)cVar6 >> 7 & 1) != 0) goto LAB_1007b1a98;
LAB_1007b1ad4:
          uStack_f8 = *(ulong *)(local_b8 + 8);
          local_100 = *(uchar **)local_b8;
          local_f0 = *(ulong *)(local_b8 + 0x10);
          pcVar21 = local_b8;
          if (-1 < local_b8[0x2f]) goto LAB_1007b1aac;
LAB_1007b1aec:
          FUN_10000f614(&local_e8,*(undefined8 *)(pcVar21 + 0x18),*(undefined8 *)(pcVar21 + 0x20));
        }
        else {
          pcVar21 = local_b8 + cVar6;
          pcVar22 = local_b8;
          if (local_b8 == pcVar21) goto LAB_1007b1ad0;
LAB_1007b1a78:
          do {
            _Var9 = ___tolower((int)*pcVar22);
            pcVar23 = pcVar22 + 1;
            *pcVar22 = (char)_Var9;
            pcVar22 = pcVar23;
          } while (pcVar23 != pcVar21);
          if (-1 < local_b8[0x17]) goto LAB_1007b1ad4;
LAB_1007b1a98:
          pcVar21 = local_b8;
          FUN_10000f614(&local_100,*(undefined8 *)local_b8,*(undefined8 *)(local_b8 + 8));
          if (pcVar21[0x2f] < '\0') goto LAB_1007b1aec;
LAB_1007b1aac:
          uStack_e0 = *(undefined8 *)(pcVar21 + 0x20);
          local_e8 = *(void **)(pcVar21 + 0x18);
          local_d8 = *(long *)(pcVar21 + 0x28);
        }
        local_d0 = param_1;
        FUN_10070be54(&local_d0,&local_100,&local_100);
        if (local_d8 < 0) {
          operator_delete(local_e8);
        }
        if ((long)local_f0 < 0) {
          operator_delete(local_100);
        }
      }
      if (local_b8 != (char *)0x0) {
        for (; local_b8 != local_b0; local_b0 = local_b0 + -0x18) {
        }
        local_b0 = local_b8;
        operator_delete(local_b8);
      }
      if ((long)local_90 < 0) {
        operator_delete(local_a0);
      }
      uVar18 = uVar18 + 1;
      uVar15 = ((long)local_88[1] - (long)local_88[0] >> 3) * -0x5555555555555555;
    } while (uVar18 <= uVar15 && uVar15 - uVar18 != 0);
  }
  if (local_88[0] != (char *******)0x0) {
    for (; local_88[0] != local_88[1]; local_88[1] = local_88[1] + -3) {
    }
    local_88[1] = local_88[0];
    operator_delete(local_88[0]);
  }
  GetHeader((char *)param_1);
  ppuVar13 = (uchar **)local_100;
  if (-1 < (long)local_f0) {
    ppuVar13 = &local_100;
  }
  iVar10 = _atoi((char *)ppuVar13);
  *(int *)(param_1 + 0x50) = iVar10;
  param_1[0x4c] = '\x01';
  GetHeader((char *)param_1);
  pppppppcVar16 = (char *******)(ulong)local_71;
  pppppppcVar19 = local_88[0];
  pppppppcVar7 = (char *******)((long)local_88[0] + (long)local_88[1]);
  if (-1 < (char)local_71) {
    pppppppcVar19 = (char *******)local_88;
    pppppppcVar7 = (char *******)((long)local_88 + (long)pppppppcVar16);
  }
  if (pppppppcVar19 != pppppppcVar7) {
    do {
      _Var9 = ___tolower((int)*(char *)pppppppcVar19);
      pppppppcVar16 = (char *******)((long)pppppppcVar19 + 1);
      *(char *)pppppppcVar19 = (char)_Var9;
      pppppppcVar19 = pppppppcVar16;
    } while (pppppppcVar16 != pppppppcVar7);
    pppppppcVar16 = (char *******)(ulong)local_71;
  }
  pppppppcVar19 = local_88[0];
  if (-1 < (char)local_71) {
    pppppppcVar19 = (char *******)local_88;
    local_88[1] = pppppppcVar16;
  }
  bVar8 = local_88[1] == (char *******)0x5;
  if ((char *******)0x4 < local_88[1]) {
    local_88[1] = (char *******)0x5;
  }
  iVar10 = _memcmp(pppppppcVar19,"close",(size_t)local_88[1]);
  param_1[0x54] = iVar10 == 0 && bVar8;
  RemoveHttpHeader((GLXHttpProtocol *)param_1);
  param_1[0x48] = '\x01';
  param_1[0x49] = '\0';
  param_1[0x4a] = '\0';
  param_1[0x4b] = '\0';
  if ((char)local_71 < '\0') {
    operator_delete(local_88[0]);
  }
  if ((long)local_f0 < 0) {
    operator_delete(local_100);
  }
  iVar10 = *(int *)(param_1 + 0x48);
joined_r0x0001007b1cd4:
  if (iVar10 == 1) {
    lVar14 = (long)(char)param_1[0x47];
    if (lVar14 < 0) {
      lVar14 = *(long *)(param_1 + 0x38);
    }
    if ((param_1[0x4c] == '\x01') && (*(int *)(param_1 + 0x50) <= (int)lVar14)) {
      param_1[0x48] = '\0';
      param_1[0x49] = '\0';
      param_1[0x4a] = '\0';
      param_1[0x4b] = '\0';
      return 1;
    }
  }
  return 0;
}



// ==== CalculateTotalLength @ 1007b2fb4 ====

/* WARNING: Type propagation algorithm not settling */
/* XPlayerLib::GLXHttpProtocol::CalculateTotalLength() */

void __thiscall XPlayerLib::GLXHttpProtocol::CalculateTotalLength(GLXHttpProtocol *this)

{
  undefined8 *******pppppppuVar1;
  ulong uVar2;
  GLXHttpProtocol *pGVar3;
  void *pvVar4;
  ulong uVar5;
  GLXHttpProtocol GVar6;
  GLXHttpProtocol *pGVar7;
  char *******pppppppcVar8;
  int iVar9;
  int iVar10;
  GLXHttpProtocol *pGVar11;
  undefined8 uVar12;
  undefined8 *******pppppppuVar13;
  size_t sVar14;
  void *pvVar15;
  char *******pppppppcVar16;
  short *psVar17;
  char *******pppppppcVar18;
  ulong uVar19;
  GLXHttpProtocol *pGVar20;
  ulong uVar21;
  undefined8 uVar22;
  uint uVar23;
  char *******local_c8;
  ulong uStack_c0;
  undefined8 local_b8;
  char *******local_b0;
  ulong uStack_a8;
  undefined8 local_a0;
  undefined8 *******local_98;
  ulong local_90;
  undefined8 local_88;
  char local_80 [8];
  char acStack_78 [8];
  undefined2 local_70;
  char local_60 [8];
  char acStack_58 [8];
  undefined2 local_50;
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  acStack_58 = (char  [8])s_Content_Length__100cb76e7._8_8_;
  local_60 = (char  [8])s_Content_Length__100cb76e7._0_8_;
  local_50 = 0x3a;
  acStack_78 = (char  [8])s_Content_length__100cb76f9._8_8_;
  local_80 = (char  [8])s_Content_length__100cb76f9._0_8_;
  local_70 = 0x3a;
  pGVar20 = this + 0x30;
  GVar6 = this[0x47];
  uVar21 = (ulong)(char)GVar6;
  pGVar7 = pGVar20;
  uVar19 = uVar21;
  if ((long)uVar21 < 0) {
    pGVar7 = *(GLXHttpProtocol **)(this + 0x30);
    uVar19 = *(ulong *)(this + 0x38);
  }
  if (3 < (long)uVar19) {
    pGVar3 = pGVar7 + uVar19;
    pGVar11 = pGVar7;
    do {
      pGVar11 = _memchr(pGVar11,0xd,uVar19 - 3);
      if (pGVar11 == (GLXHttpProtocol *)0x0) break;
      if (*(int *)pGVar11 == 0xa0d0a0d) {
        uVar12 = 0xffffffff;
        if ((pGVar11 == pGVar3) || ((int)((long)pGVar11 - (long)pGVar7) < 0)) goto LAB_1007b3078;
        uVar19 = (long)pGVar11 - (long)pGVar7 & 0x7fffffff;
        if ((char)GVar6 < '\0') {
          pGVar20 = *(GLXHttpProtocol **)(this + 0x30);
          uVar21 = *(ulong *)(this + 0x38);
        }
        if (uVar19 <= uVar21) {
          uVar21 = uVar19;
        }
        if (uVar21 < 0x17) {
          local_88 = CONCAT17((char)uVar21,(undefined7)local_88);
          pppppppuVar13 = &local_98;
        }
        else {
          uVar19 = (uVar21 & 0x7ffffff8) + 8;
          uVar2 = 0x19;
          if (uVar19 != 0x18) {
            uVar2 = uVar19;
          }
          pppppppuVar13 = operator_new(uVar2);
          local_88 = uVar2 | 0x8000000000000000;
          local_98 = pppppppuVar13;
          local_90 = uVar21;
        }
        _memmove(pppppppuVar13,pGVar20,uVar21);
        *(undefined1 *)((long)pppppppuVar13 + uVar21) = 0;
        uVar21 = local_90;
        pppppppuVar13 = local_98;
        if (-1 < (long)local_88) {
          uVar21 = local_88 >> 0x38;
          pppppppuVar13 = &local_98;
        }
        sVar14 = _strlen(local_60);
        iVar9 = 0;
        if (sVar14 == 0) goto LAB_1007b31b4;
        pvVar4 = (void *)((long)pppppppuVar13 + uVar21);
        iVar10 = (int)pppppppuVar13;
        uVar19 = uVar21;
        pppppppuVar1 = pppppppuVar13;
        goto joined_r0x0001007b315c;
      }
      pGVar11 = pGVar11 + 1;
      uVar19 = (long)pGVar3 - (long)pGVar11;
    } while (3 < (long)uVar19);
  }
  uVar12 = 0xffffffff;
  goto LAB_1007b3078;
LAB_1007b31b4:
  iVar10 = XP_API_STRLEN(local_60);
  uVar19 = (ulong)(iVar10 + iVar9);
  uVar21 = (ulong)local_88._7_1_;
  if ((long)uVar21 < 0) {
    uVar21 = local_90;
    pppppppuVar13 = local_98;
    if (local_90 < uVar19) goto LAB_1007b35d0;
  }
  else {
    if (uVar21 < uVar19) {
LAB_1007b35d0:
                    /* WARNING: Subroutine does not return */
      FUN_10000f58c();
    }
    pppppppuVar13 = &local_98;
  }
  uVar21 = uVar21 - uVar19;
  if (0x7ffffffffffffff6 < uVar21) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (uVar21 < 0x17) {
    local_a0 = CONCAT17((char)uVar21,(undefined7)local_a0);
    pppppppcVar16 = (char *******)&local_b0;
  }
  else {
    uVar2 = (uVar21 & 0x7ffffffffffffff8) + 8;
    uVar5 = 0x19;
    if (uVar2 != 0x18) {
      uVar5 = uVar2;
    }
    pppppppcVar16 = operator_new(uVar5);
    local_a0 = uVar5 | 0x8000000000000000;
    local_b0 = pppppppcVar16;
    uStack_a8 = uVar21;
  }
  _memmove(pppppppcVar16,(void *)((long)pppppppuVar13 + uVar19),uVar21);
  *(char *)((long)pppppppcVar16 + uVar21) = '\0';
  pppppppcVar8 = local_b0;
  uVar23 = (uint)(char)local_a0._7_1_;
  uVar21 = uStack_a8;
  pppppppcVar16 = local_b0;
  if (-1 < (int)uVar23) {
    uVar21 = (ulong)local_a0._7_1_;
    pppppppcVar16 = (char *******)&local_b0;
  }
  if (1 < (long)uVar21) {
    pppppppcVar18 = pppppppcVar16;
    uVar19 = uVar21;
    do {
      psVar17 = _memchr(pppppppcVar18,0xd,uVar19 - 1);
      if (psVar17 == (short *)0x0) goto LAB_1007b345c;
      if (*psVar17 == 0xa0d) {
        if ((psVar17 == (short *)((long)pppppppcVar16 + uVar21)) ||
           ((int)((long)psVar17 - (long)pppppppcVar16) < 0)) goto LAB_1007b3498;
        uVar19 = (long)psVar17 - (long)pppppppcVar16 & 0x7fffffff;
        if (uVar19 <= uVar21) {
          uVar21 = uVar19;
        }
        if (uVar21 < 0x17) {
          local_b8 = CONCAT17((char)uVar21,(undefined7)local_b8);
          pppppppcVar18 = (char *******)&local_c8;
        }
        else {
          uVar19 = (uVar21 & 0x7ffffff8) + 8;
          uVar2 = 0x19;
          if (uVar19 != 0x18) {
            uVar2 = uVar19;
          }
          pppppppcVar18 = operator_new(uVar2);
          local_b8 = uVar2 | 0x8000000000000000;
          local_c8 = pppppppcVar18;
          uStack_c0 = uVar21;
        }
        _memmove(pppppppcVar18,pppppppcVar16,uVar21);
        *(char *)((long)pppppppcVar18 + uVar21) = '\0';
        if ((int)uVar23 < 0) {
          operator_delete(pppppppcVar8);
        }
        uStack_a8 = uStack_c0;
        local_b0 = local_c8;
        local_a0 = local_b8;
        pppppppcVar16 = local_c8;
        if (-1 < (long)local_b8) {
          pppppppcVar16 = (char *******)&local_b0;
        }
        uVar12 = XP_API_ATOI((char *)pppppppcVar16);
        goto LAB_1007b3584;
      }
      pppppppcVar18 = (char *******)((long)psVar17 + 1);
      uVar19 = (long)((long)pppppppcVar16 + uVar21) - (long)pppppppcVar18;
    } while (1 < (long)uVar19);
  }
LAB_1007b3450:
  uVar12 = 0;
  uVar22 = 0;
LAB_1007b358c:
  if ((uVar23 >> 7 & 1) != 0) {
    operator_delete(local_b0);
  }
  if ((int)uVar22 == 0) {
    uVar12 = 0xffffffff;
  }
  goto LAB_1007b35ac;
code_r0x0001007b3440:
  pppppppcVar18 = (char *******)((long)psVar17 + 1);
  uVar19 = (long)((long)pppppppcVar16 + uVar21) - (long)pppppppcVar18;
  if ((long)uVar19 < 2) goto LAB_1007b3450;
  goto LAB_1007b3424;
joined_r0x0001007b315c:
  if (((long)uVar19 < (long)sVar14) ||
     (pvVar15 = _memchr(pppppppuVar1,0xd,(uVar19 - sVar14) + 1), pvVar15 == (void *)0x0))
  goto LAB_1007b31dc;
  iVar9 = _memcmp(pvVar15,local_60,sVar14);
  if (iVar9 != 0) {
    pppppppuVar1 = (undefined8 *******)((long)pvVar15 + 1);
    uVar19 = (long)pvVar4 - (long)pppppppuVar1;
    goto joined_r0x0001007b315c;
  }
  if ((pvVar15 != pvVar4) && (iVar9 = (int)pvVar15 - iVar10, -1 < iVar9)) goto LAB_1007b31b4;
LAB_1007b31dc:
  sVar14 = _strlen(local_80);
  iVar9 = 0;
  if (sVar14 == 0) {
LAB_1007b3354:
    iVar10 = XP_API_STRLEN(local_80);
    uVar19 = (ulong)(iVar10 + iVar9);
    uVar21 = (ulong)local_88._7_1_;
    if ((long)uVar21 < 0) {
      uVar21 = local_90;
      pppppppuVar13 = local_98;
      if (local_90 < uVar19) goto LAB_1007b35e0;
    }
    else {
      if (uVar21 < uVar19) {
LAB_1007b35e0:
                    /* WARNING: Subroutine does not return */
        FUN_10000f58c();
      }
      pppppppuVar13 = &local_98;
    }
    uVar21 = uVar21 - uVar19;
    if (0x7ffffffffffffff6 < uVar21) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (uVar21 < 0x17) {
      local_a0 = CONCAT17((char)uVar21,(undefined7)local_a0);
      pppppppcVar16 = (char *******)&local_b0;
    }
    else {
      uVar2 = (uVar21 & 0x7ffffffffffffff8) + 8;
      uVar5 = 0x19;
      if (uVar2 != 0x18) {
        uVar5 = uVar2;
      }
      pppppppcVar16 = operator_new(uVar5);
      local_a0 = uVar5 | 0x8000000000000000;
      local_b0 = pppppppcVar16;
      uStack_a8 = uVar21;
    }
    _memmove(pppppppcVar16,(void *)((long)pppppppuVar13 + uVar19),uVar21);
    *(char *)((long)pppppppcVar16 + uVar21) = '\0';
    pppppppcVar8 = local_b0;
    uVar23 = (uint)(char)local_a0._7_1_;
    uVar21 = uStack_a8;
    pppppppcVar16 = local_b0;
    if (-1 < (int)uVar23) {
      uVar21 = (ulong)local_a0._7_1_;
      pppppppcVar16 = (char *******)&local_b0;
    }
    if (1 < (long)uVar21) {
      pppppppcVar18 = pppppppcVar16;
      uVar19 = uVar21;
LAB_1007b3424:
      psVar17 = _memchr(pppppppcVar18,0xd,uVar19 - 1);
      if (psVar17 == (short *)0x0) {
LAB_1007b345c:
        uVar12 = 0;
        uVar22 = 0;
      }
      else {
        if (*psVar17 != 0xa0d) goto code_r0x0001007b3440;
        if ((psVar17 == (short *)((long)pppppppcVar16 + uVar21)) ||
           ((int)((long)psVar17 - (long)pppppppcVar16) < 0)) {
LAB_1007b3498:
          uVar12 = 0;
          uVar22 = uVar12;
        }
        else {
          uVar19 = (long)psVar17 - (long)pppppppcVar16 & 0x7fffffff;
          if (uVar19 <= uVar21) {
            uVar21 = uVar19;
          }
          if (uVar21 < 0x17) {
            local_b8 = CONCAT17((char)uVar21,(undefined7)local_b8);
            pppppppcVar18 = (char *******)&local_c8;
          }
          else {
            uVar19 = (uVar21 & 0x7ffffff8) + 8;
            uVar2 = 0x19;
            if (uVar19 != 0x18) {
              uVar2 = uVar19;
            }
            pppppppcVar18 = operator_new(uVar2);
            local_b8 = uVar2 | 0x8000000000000000;
            local_c8 = pppppppcVar18;
            uStack_c0 = uVar21;
          }
          _memmove(pppppppcVar18,pppppppcVar16,uVar21);
          *(char *)((long)pppppppcVar18 + uVar21) = '\0';
          if ((int)uVar23 < 0) {
            operator_delete(pppppppcVar8);
          }
          uStack_a8 = uStack_c0;
          local_b0 = local_c8;
          local_a0 = local_b8;
          pppppppcVar16 = local_c8;
          if (-1 < (long)local_b8) {
            pppppppcVar16 = (char *******)&local_b0;
          }
          uVar12 = XP_API_ATOI((char *)pppppppcVar16);
LAB_1007b3584:
          uVar23 = (uint)local_a0._7_1_;
          uVar22 = 1;
        }
      }
      goto LAB_1007b358c;
    }
    goto LAB_1007b3450;
  }
  while ((long)sVar14 <= (long)uVar21) {
    pvVar15 = _memchr(pppppppuVar13,0xd,(uVar21 - sVar14) + 1);
    uVar12 = 0;
    if (pvVar15 == (void *)0x0) goto LAB_1007b35ac;
    iVar9 = _memcmp(pvVar15,local_80,sVar14);
    if (iVar9 == 0) {
      uVar12 = 0;
      if ((pvVar15 == pvVar4) || (iVar9 = (int)pvVar15 - iVar10, iVar9 < 0)) goto LAB_1007b35ac;
      goto LAB_1007b3354;
    }
    pppppppuVar13 = (undefined8 *******)((long)pvVar15 + 1);
    uVar21 = (long)pvVar4 - (long)pppppppuVar13;
  }
  uVar12 = 0;
LAB_1007b35ac:
  if ((long)local_88 < 0) {
    operator_delete(local_98);
  }
LAB_1007b3078:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_48) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail(uVar12);
  }
  return;
}



// ==== OnResponseReady @ 1007c5620 ====

/* XPlayerLib::GLXWebComponent::OnResponseReady(XPlayerLib::EventDispatcher&, XPlayerLib::GLXEvent&)
    */

void __thiscall
XPlayerLib::GLXWebComponent::OnResponseReady
          (GLXWebComponent *this,EventDispatcher *param_1,GLXEvent *param_2)

{
  undefined8 *puVar1;
  int iVar2;
  uint uVar3;
  Value *pVVar4;
  long *******ppppppplVar5;
  long lVar6;
  bool bVar7;
  ulong uVar8;
  undefined8 *puVar9;
  void *local_148 [2];
  char local_131;
  long ******local_130;
  long local_128;
  byte local_119;
  Value aVStack_118 [24];
  void *local_100;
  undefined8 *local_f8;
  undefined8 *local_f0;
  undefined8 local_e0;
  undefined8 local_d8;
  undefined1 auStack_d0 [48];
  void *local_a0;
  char local_89;
  void *local_60;
  char local_49;
  undefined8 *puVar10;
  
  iVar2 = *(int *)(param_2 + 0x60);
  *(int *)(this + 0x68) = iVar2;
  if (iVar2 != 200) goto LAB_1007c5a7c;
  if ((char)this[0x37] < '\0') {
    if (*(long *)(this + 0x28) == 0) goto LAB_1007c5a7c;
  }
  else if (this[0x37] == (GLXWebComponent)0x0) goto LAB_1007c5a7c;
  Json::Reader::Reader((Reader *)&local_100);
  Json::Value::Value(aVStack_118,0);
  iVar2 = Json::Reader::parse((Reader *)&local_100,(string *)(param_2 + 0x18),aVStack_118,true);
  if ((iVar2 == 0) || (iVar2 = Json::Value::isObject(aVStack_118), iVar2 == 0)) {
LAB_1007c5980:
    std::string::assign((char *)(this + 0x98));
    bVar7 = false;
    this[0x119] = (GLXWebComponent)0x1;
  }
  else {
    pVVar4 = (Value *)Json::Value::operator[](aVStack_118,"status");
    iVar2 = Json::Value::isString(pVVar4);
    if (iVar2 == 0) goto LAB_1007c5980;
    Json::Value::operator[](aVStack_118,"status");
    Json::Value::asString();
    if ((char)local_119 < '\0') {
      ppppppplVar5 = (long *******)local_130;
      if (local_128 == 1) goto LAB_1007c56f8;
      goto LAB_1007c5738;
    }
    if (local_119 != 1) goto LAB_1007c5980;
    ppppppplVar5 = &local_130;
LAB_1007c56f8:
    if (*(char *)ppppppplVar5 == '0') {
      pVVar4 = (Value *)Json::Value::operator[](aVStack_118,"action");
      iVar2 = Json::Value::isString(pVVar4);
      if (iVar2 == 0) goto LAB_1007c5738;
      pVVar4 = (Value *)Json::Value::operator[](aVStack_118,"characters");
      uVar3 = Json::Value::isArray(pVVar4);
    }
    else {
LAB_1007c5738:
      uVar3 = 0;
    }
    if ((char)local_119 < '\0') {
      operator_delete(local_130);
      if ((uVar3 & 1) != 0) goto LAB_1007c5758;
      goto LAB_1007c5980;
    }
    if (uVar3 == 0) goto LAB_1007c5980;
LAB_1007c5758:
    if (*(int *)(this + 0x140) == 0xc) {
      Json::Value::operator[](aVStack_118,"action");
      Json::Value::asString();
      uVar3 = (uint)(char)local_119;
      if ((char)local_119 < '\0') {
        ppppppplVar5 = (long *******)local_130;
        if (local_128 == 0xf) goto LAB_1007c57d0;
        operator_delete(local_130);
      }
      else if (local_119 == 0xf) {
        ppppppplVar5 = &local_130;
LAB_1007c57d0:
        if (*ppppppplVar5 == (long ******)0x75736e6f63746567 &&
            *(long *)((long)ppppppplVar5 + 7) == 0x6f666e6964656d75) {
          pVVar4 = (Value *)Json::Value::operator[](aVStack_118,"slots");
          uVar8 = Json::Value::isArray(pVVar4);
          uVar3 = (uint)local_119;
        }
        else {
          uVar8 = 0;
        }
        if ((uVar3 >> 7 & 1) != 0) {
          operator_delete(local_130);
        }
        if ((uVar8 & 1) != 0) {
          pVVar4 = (Value *)Json::Value::operator[](aVStack_118,"character_slot_count");
          iVar2 = Json::Value::isString(pVVar4);
          if (iVar2 != 0) {
            pVVar4 = (Value *)Json::Value::operator[](aVStack_118,"rune");
            iVar2 = Json::Value::isString(pVVar4);
            if (iVar2 != 0) {
              pVVar4 = (Value *)Json::Value::operator[](aVStack_118,"gold");
              iVar2 = Json::Value::isString(pVVar4);
              if (iVar2 != 0) {
                pVVar4 = (Value *)Json::Value::operator[](aVStack_118,"sub_expired");
                iVar2 = Json::Value::isString(pVVar4);
                if (iVar2 != 0) {
                  pVVar4 = (Value *)Json::Value::operator[](aVStack_118,"time");
                  iVar2 = Json::Value::isString(pVVar4);
                  if (iVar2 != 0) {
                    pVVar4 = (Value *)Json::Value::operator[](aVStack_118,"game_master_level");
                    iVar2 = Json::Value::isString(pVVar4);
                    if (iVar2 != 0) {
                      pVVar4 = (Value *)Json::Value::operator[](aVStack_118,"subscription_status");
                      uVar8 = Json::Value::isString(pVVar4);
                      goto joined_r0x0001007c5898;
                    }
                  }
                }
              }
            }
          }
        }
      }
      goto LAB_1007c5980;
    }
    Json::Value::operator[](aVStack_118,"action");
    Json::Value::asString();
    if ((char)local_119 < '\0') {
      ppppppplVar5 = (long *******)local_130;
      if (local_128 == 0x10) goto LAB_1007c581c;
LAB_1007c584c:
      Json::Value::operator[](aVStack_118,"action");
      Json::Value::asString();
      uVar8 = FUN_10007ea30(local_148,"getusercharactor");
      if (local_131 < '\0') {
        operator_delete(local_148[0]);
      }
      if ((char)local_119 < '\0') {
LAB_1007c5890:
        operator_delete(local_130);
      }
    }
    else {
      if (local_119 != 0x10) goto LAB_1007c584c;
      ppppppplVar5 = &local_130;
LAB_1007c581c:
      if (*ppppppplVar5 != (long ******)0x6372657375746567 ||
          ppppppplVar5[1] != (long ******)0x7265746361726168) goto LAB_1007c584c;
      uVar8 = 1;
      if (((uint)(int)(char)local_119 >> 7 & 1) != 0) goto LAB_1007c5890;
    }
joined_r0x0001007c5898:
    if ((uVar8 & 1) == 0) goto LAB_1007c5980;
    bVar7 = true;
  }
  Json::Value::~Value(aVStack_118);
  if (local_49 < '\0') {
    operator_delete(local_60);
  }
  if (local_89 < '\0') {
    operator_delete(local_a0);
  }
  FUN_100080404(auStack_d0);
  local_d8 = 0;
  lVar6 = (long)local_f0 - (long)local_f8;
  puVar1 = local_f0;
  while (uVar8 = lVar6 >> 3, local_f0 = puVar1, 2 < uVar8) {
    operator_delete((void *)*local_f8);
    local_f8 = local_f8 + 1;
    puVar1 = local_f0;
    lVar6 = (long)local_f0 - (long)local_f8;
  }
  if (uVar8 == 1) {
    local_e0 = 0x100;
  }
  else if (uVar8 == 2) {
    local_e0 = 0x200;
  }
  puVar9 = local_f8;
  if (local_f8 != puVar1) {
    do {
      puVar10 = puVar9 + 1;
      operator_delete((void *)*puVar9);
      puVar9 = puVar10;
    } while (puVar10 != puVar1);
    if ((long)local_f8 - (long)local_f0 != 0) {
      local_f0 = (undefined8 *)
                 ((long)local_f0 + (((long)local_f8 - (long)local_f0) + 7U & 0xfffffffffffffff8));
    }
  }
  if (local_100 != (void *)0x0) {
    operator_delete(local_100);
  }
  if (!bVar7) {
    return;
  }
LAB_1007c5a7c:
  FUN_1007dc534(this + 0xb0,param_2);
  std::string::operator=((string *)(this + 0x98),(string *)(param_2 + 0x18));
  if (*(int *)(param_2 + 0x60) == 200) {
    this[0x118] = (GLXWebComponent)0x1;
  }
  else {
    this[0x119] = (GLXWebComponent)0x1;
  }
  return;
}



// ==== OnIoError @ 1007c5b2c ====

/* XPlayerLib::GLXWebComponent::OnIoError(XPlayerLib::EventDispatcher&, XPlayerLib::GLXEvent&) */

void __thiscall
XPlayerLib::GLXWebComponent::OnIoError
          (GLXWebComponent *this,EventDispatcher *param_1,GLXEvent *param_2)

{
  GLXProxyEvent *this_00;
  GLXProxyEvent *pGVar1;
  
  this[0x11b] = (GLXWebComponent)0x1;
  if (*(long **)(this + 0x120) != (long *)0x0) {
    (**(code **)(**(long **)(this + 0x120) + 8))();
    *(undefined8 *)(this + 0x120) = 0;
  }
  pGVar1 = *(GLXProxyEvent **)(param_2 + 0x10);
  if (pGVar1 != (GLXProxyEvent *)0x0) {
    this_00 = operator_new(0x28);
    GLXProxyEvent::GLXProxyEvent(this_00,*(undefined4 *)(pGVar1 + 8));
    *(GLXProxyEvent **)(this + 0x120) = this_00;
    GLXProxyEvent::operator=(this_00,pGVar1);
    return;
  }
  return;
}



