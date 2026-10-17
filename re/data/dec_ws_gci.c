// ==== SendGetConsumedInfo @ 1000770bc ====

/* WebSession::SendGetConsumedInfo() */

undefined8 __thiscall WebSession::SendGetConsumedInfo(WebSession *this)

{
  ulong uVar1;
  ulong uVar2;
  char *pcVar3;
  size_t sVar4;
  undefined8 ****ppppuVar5;
  undefined1 **ppuVar6;
  undefined8 uVar7;
  long *plVar8;
  long lVar9;
  undefined1 *local_80;
  size_t sStack_78;
  undefined8 local_70;
  undefined8 ***local_68;
  size_t sStack_60;
  undefined8 local_58;
  
  ppuVar6 = &local_80;
  lVar9 = *(long *)(this + 0x40);
  RecreateWeb(this,(Web **)(this + 0x10));
  plVar8 = *(long **)(this + 0x10);
  pcVar3 = (char *)Game::GetGGI();
  sVar4 = _strlen(pcVar3);
  if (0x7ffffffffffffff6 < sVar4) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (sVar4 < 0x17) {
    local_58 = CONCAT17((char)sVar4,(undefined7)local_58);
    ppppuVar5 = &local_68;
  }
  else {
    uVar1 = (sVar4 & 0x7ffffffffffffff8) + 8;
    uVar2 = 0x19;
    if (uVar1 != 0x18) {
      uVar2 = uVar1;
    }
    ppppuVar5 = operator_new(uVar2);
    local_58 = uVar2 | 0x8000000000000000;
    local_68 = ppppuVar5;
    sStack_60 = sVar4;
  }
  _memmove(ppppuVar5,pcVar3,sVar4);
  *(undefined1 *)((long)ppppuVar5 + sVar4) = 0;
  pcVar3 = (char *)Game::GetVenderID();
  sVar4 = _strlen(pcVar3);
  if (0x7ffffffffffffff6 < sVar4) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (sVar4 < 0x17) {
    local_70 = CONCAT17((char)sVar4,(undefined7)local_70);
  }
  else {
    uVar1 = (sVar4 & 0x7ffffffffffffff8) + 8;
    uVar2 = 0x19;
    if (uVar1 != 0x18) {
      uVar2 = uVar1;
    }
    ppuVar6 = operator_new(uVar2);
    local_70 = uVar2 | 0x8000000000000000;
    local_80 = (undefined1 *)ppuVar6;
    sStack_78 = sVar4;
  }
  _memmove(ppuVar6,pcVar3,sVar4);
  *(undefined1 *)((long)ppuVar6 + sVar4) = 0;
  uVar7 = (**(code **)(*plVar8 + 0x70))(plVar8,lVar9 + 0x18,&local_68,&local_80);
  if ((long)local_70 < 0) {
    operator_delete(local_80);
  }
  if ((long)local_58 < 0) {
    operator_delete(local_68);
  }
  return uVar7;
}



// ==== InitGetConsumedInfo @ 10007afd8 ====

/* WebSession::InitGetConsumedInfo(std::string const&, WebSession::State_GetConsumedInfo) */

void __thiscall WebSession::InitGetConsumedInfo(WebSession *this,string *param_1,undefined4 param_3)

{
  WebSession *pWVar1;
  ulong uVar2;
  long *plVar3;
  long lVar4;
  undefined4 local_90;
  undefined1 local_8c;
  void *local_88;
  undefined8 uStack_80;
  long local_78;
  void *pvStack_70;
  undefined8 local_68;
  long lStack_60;
  void *local_58;
  undefined8 uStack_50;
  long local_48;
  undefined4 local_40;
  undefined4 local_28;
  
  uVar2 = *(ulong *)(param_1 + 8);
  if (-1 < (char)param_1[0x17]) {
    uVar2 = (ulong)(byte)param_1[0x17];
  }
  if (uVar2 != 0) {
    local_48 = 0;
    uStack_50 = 0;
    local_58 = (void *)0x0;
    lStack_60 = 0;
    local_68 = 0;
    pvStack_70 = (void *)0x0;
    local_78 = 0;
    uStack_80 = 0;
    local_88 = (void *)0x0;
    local_8c = 0;
    local_28 = 0;
    local_90 = 5;
    std::string::operator=((string *)&local_88,param_1);
    local_40 = param_3;
    plVar3 = operator_new(0x80);
    *plVar3 = 0;
    plVar3[1] = 0;
    FUN_1000832dc(this + 0x48,plVar3 + 2,&local_90);
    pWVar1 = this + 0x38;
    lVar4 = *(long *)pWVar1;
    *plVar3 = lVar4;
    plVar3[1] = (long)pWVar1;
    *(long **)(lVar4 + 8) = plVar3;
    *(long **)pWVar1 = plVar3;
    *(long *)(this + 0x48) = *(long *)(this + 0x48) + 1;
    if (local_48 < 0) {
      operator_delete(local_58);
    }
    if (lStack_60 < 0) {
      operator_delete(pvStack_70);
    }
    if (local_78 < 0) {
      operator_delete(local_88);
    }
  }
  return;
}



// ==== GetErrorCode @ 10007c8cc ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WebSession::GetErrorCode(XPlayerLib::GLXEvent&) */

int __thiscall WebSession::GetErrorCode(WebSession *this,GLXEvent *param_1)

{
  int iVar1;
  ulong uVar2;
  uint3 uVar3;
  int iVar4;
  GLXEvent *pGVar5;
  char cVar6;
  char cVar7;
  uint uVar8;
  uint uVar9;
  
  if ((*(int *)(param_1 + 0x68) == 1) && (*(int *)(param_1 + 0x10) != 0)) {
    return *(int *)(param_1 + 0x10) + 50000;
  }
  if (*(int *)(param_1 + 8) != 0) {
    return *(int *)(param_1 + 8) + 40000;
  }
  pGVar5 = param_1 + 0x38;
  if ((char)param_1[0x4f] < '\0') {
    if (*(long *)(param_1 + 0x40) != 0) {
      pGVar5 = *(GLXEvent **)pGVar5;
      goto LAB_10007c92c;
    }
  }
  else if (param_1[0x4f] != (GLXEvent)0x0) {
LAB_10007c92c:
    iVar4 = _atoi((char *)pGVar5);
    goto LAB_10007c938;
  }
  iVar4 = 0;
LAB_10007c938:
  uVar2 = CONCAT17((char)((uint)iVar4 >> 0x18),
                   CONCAT16((char)((uint)iVar4 >> 0x10),
                            CONCAT15((char)((uint)iVar4 >> 8),CONCAT14((char)iVar4,iVar4)))) &
          DAT_100d099a8;
  uVar8 = (uint)uVar2;
  cVar6 = -(0x130 < uVar8);
  uVar9 = (uint)(uVar2 >> 0x20);
  cVar7 = -(500 < uVar9);
  uVar3 = CONCAT12(cVar7,CONCAT11(cVar6,-(iVar4 != 0))) ^
          CONCAT12(cVar7,CONCAT11(cVar6,-(iVar4 != 0))) ^
          CONCAT12(-(uVar9 == 500),CONCAT11(-(uVar8 == 0x130),-(iVar4 == 0)));
  uVar2 = CONCAT17(-((char)((char)(uVar3 >> 0x10) << 7) < '\0'),
                   CONCAT16(-((char)((char)(uVar3 >> 8) << 7) < '\0'),
                            CONCAT15(-((char)((char)uVar3 << 7) < '\0'),
                                     CONCAT14(-((char)((iVar4 - 0x12dU < 2) * -0x80) < '\0'),
                                              CONCAT13(-((char)(((uint)(iVar4 + (int)((ulong)
                                                  _UNK_100d09988 >> 0x20)) <
                                                  (uint)((ulong)_UNK_100d09998 >> 0x20)) * -0x80) <
                                                  '\0'),CONCAT12(-((char)(((uint)(iVar4 + (int)
                                                  _UNK_100d09988) < (uint)_UNK_100d09998) * -0x80) <
                                                  '\0'),CONCAT11(-((char)(((uint)(iVar4 + (int)((
                                                  ulong)_DAT_100d09980 >> 0x20)) <
                                                  (uint)((ulong)_DAT_100d09990 >> 0x20)) * -0x80) <
                                                  '\0'),-((char)(((uint)(iVar4 + (int)_DAT_100d09980
                                                                        ) < (uint)_DAT_100d09990) *
                                                                -0x80) < '\0')))))))) &
          DAT_100d099b0;
  if ((char)((char)uVar2 + (char)(uVar2 >> 8) + (char)(uVar2 >> 0x10) + (char)(uVar2 >> 0x18) +
             (char)(uVar2 >> 0x20) + (char)(uVar2 >> 0x28) + (char)(uVar2 >> 0x30) +
            (char)(uVar2 >> 0x38)) == '\0') {
    iVar4 = -1;
  }
  iVar1 = 0;
  if (iVar4 != 0) {
    iVar1 = iVar4 + 50000;
  }
  return iVar1;
}



// ==== HandleUpdateServerInfo @ 100076158 ====

/* WebSession::HandleUpdateServerInfo(XPlayerLib::EventDispatcher&, XPlayerLib::GLXEvent&) */

void __thiscall
WebSession::HandleUpdateServerInfo(WebSession *this,EventDispatcher *param_1,GLXEvent *param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  GLXEvent *pGVar4;
  WebSession *pWVar5;
  WebSession *pWVar6;
  
  this[0x30d] = (WebSession)0x0;
  if (*(int *)(param_2 + 8) != 0) {
    this[0x30c] = (WebSession)0x0;
    goto LAB_100076178;
  }
  pGVar4 = param_2 + 0x38;
  if ((char)param_2[0x4f] < '\0') {
    if (*(long *)(param_2 + 0x40) != 0) {
      pGVar4 = *(GLXEvent **)pGVar4;
      goto LAB_1000761d4;
    }
  }
  else if (param_2[0x4f] != (GLXEvent)0x0) {
LAB_1000761d4:
    iVar3 = _atoi((char *)pGVar4);
    if (iVar3 != 0) {
LAB_100076178:
      *(undefined4 *)(this + 800) = 0;
      *(undefined4 *)(this + 0x318) = 0xffffffff;
      *(undefined8 *)(this + 0x328) = 0;
      uVar2 = -(*(int *)(this + 0x314) + 1U);
      uVar1 = *(int *)(this + 0x314) + 1U & 3;
      if (-1 < (int)uVar2) {
        uVar1 = -(uVar2 & 3);
      }
      *(uint *)(this + 0x314) = uVar1;
      return;
    }
  }
  pWVar6 = this + 0x508;
  if (pWVar6 == (WebSession *)(param_2 + 0x70)) goto LAB_100076248;
  if (*(long *)(this + 0x518) == 0) {
    pWVar5 = (WebSession *)FUN_100080870(pWVar6,*(undefined8 *)(param_2 + 0x78),pWVar6);
    pWVar6 = this + 0x510;
    *(WebSession **)(this + 0x510) = pWVar5;
    if (pWVar5 != (WebSession *)0x0) {
      *(WebSession **)(pWVar5 + 0x10) = pWVar6;
      goto LAB_100076230;
    }
  }
  else {
    pWVar5 = (WebSession *)
             FUN_1000806f8(pWVar6,*(undefined8 *)(this + 0x510),*(undefined8 *)(param_2 + 0x78),
                           pWVar6);
    *(WebSession **)(this + 0x510) = pWVar5;
    if (pWVar5 == (WebSession *)0x0) {
      pWVar6 = this + 0x510;
    }
    else {
LAB_100076230:
      do {
        pWVar6 = pWVar5;
        pWVar5 = *(WebSession **)pWVar6;
      } while (*(WebSession **)pWVar6 != (WebSession *)0x0);
    }
  }
  *(WebSession **)(this + 0x508) = pWVar6;
  *(undefined8 *)(this + 0x518) = *(undefined8 *)(param_2 + 0x80);
LAB_100076248:
  ApplyServerInfo(this);
  this[0x30c] = (WebSession)0x1;
  *(undefined4 *)(this + 800) = 0;
  *(undefined4 *)(this + 0x318) = 0xffffffff;
  *(undefined8 *)(this + 0x328) = 0;
  ApplyPreferredLoginWebApi(this);
  return;
}



// ==== SendUpdateServerInfo @ 10007854c ====

/* WebSession::SendUpdateServerInfo() */

undefined8 __thiscall WebSession::SendUpdateServerInfo(WebSession *this)

{
  ulong uVar1;
  ulong uVar2;
  int iVar3;
  size_t sVar4;
  time_t tVar5;
  undefined8 ****ppppuVar6;
  undefined1 **ppuVar7;
  undefined8 uVar8;
  uint uVar9;
  long *plVar10;
  char *pcVar11;
  long lVar12;
  undefined1 *local_80;
  size_t sStack_78;
  undefined8 local_70;
  undefined8 ***local_68;
  size_t local_60;
  undefined8 local_58;
  
  ppuVar7 = &local_80;
  lVar12 = *(long *)(this + 0x40);
  pcVar11 = (&PTR_s_https___b_api_worldofchaos_is_op_100e71388)[(long)*(int *)(this + 0x314) * 7];
  if (((*PTR_instance_100f7cea0 & 1) == 0) &&
     (iVar3 = ___cxa_guard_acquire(PTR_instance_100f7cea0), iVar3 != 0)) {
    XPlayerLib::ServerConfig::ServerConfig((ServerConfig *)PTR_instance_100f7ddc8);
    ___cxa_atexit(XPlayerLib::ServerConfig::~ServerConfig,PTR_instance_100f7ddc8,0x100000000);
    ___cxa_guard_release(PTR_instance_100f7cea0);
  }
  sVar4 = _strlen(pcVar11);
  if (sVar4 < 0x7ffffffffffffff7) {
    if (sVar4 < 0x17) {
      local_58 = CONCAT17((char)sVar4,(undefined7)local_58);
      ppppuVar6 = &local_68;
    }
    else {
      uVar1 = (sVar4 & 0x7ffffffffffffff8) + 8;
      uVar2 = 0x19;
      if (uVar1 != 0x18) {
        uVar2 = uVar1;
      }
      ppppuVar6 = operator_new(uVar2);
      local_58 = uVar2 | 0x8000000000000000;
      local_68 = ppppuVar6;
      local_60 = sVar4;
    }
    _memmove(ppppuVar6,pcVar11,sVar4);
    *(undefined1 *)((long)ppppuVar6 + sVar4) = 0;
    XPlayerLib::ServerConfig::m_isUCBuild = 1;
    uVar9 = (uint)(char)local_58._7_1_;
    sVar4 = local_60;
    if (-1 < (int)uVar9) {
      sVar4 = (ulong)local_58._7_1_;
    }
    if (sVar4 != 0) {
      std::string::operator=((string *)&XPlayerLib::ServerConfig::m_UCWebUrl,(string *)&local_68);
      uVar9 = (uint)local_58._7_1_;
    }
    if ((uVar9 >> 7 & 1) != 0) {
      operator_delete(local_68);
    }
    iVar3 = 1;
    if (1 < *(int *)(this + 0x31c) + 1U) {
      iVar3 = *(int *)(this + 0x31c) + 1;
    }
    *(int *)(this + 0x31c) = iVar3;
    *(int *)(this + 800) = iVar3;
    *(undefined4 *)(this + 0x318) = *(undefined4 *)(this + 0x314);
    *(int *)(lVar12 + 0x78) = iVar3;
    tVar5 = _time((time_t *)0x0);
    *(time_t *)(this + 0x328) = tVar5;
    RecreateWeb(this,(Web **)(this + 0x10));
    pcVar11 = (char *)Game::GetVersion();
    sVar4 = _strlen(pcVar11);
    if (sVar4 < 0x7ffffffffffffff7) {
      if (sVar4 < 0x17) {
        local_58 = CONCAT17((char)sVar4,(undefined7)local_58);
        ppppuVar6 = &local_68;
      }
      else {
        uVar1 = (sVar4 & 0x7ffffffffffffff8) + 8;
        uVar2 = 0x19;
        if (uVar1 != 0x18) {
          uVar2 = uVar1;
        }
        ppppuVar6 = operator_new(uVar2);
        local_58 = uVar2 | 0x8000000000000000;
        local_68 = ppppuVar6;
        local_60 = sVar4;
      }
      _memmove(ppppuVar6,pcVar11,sVar4);
      *(undefined1 *)((long)ppppuVar6 + sVar4) = 0;
      plVar10 = *(long **)(this + 0x10);
      pcVar11 = (char *)Game::GetGGI();
      sVar4 = _strlen(pcVar11);
      if (0x7ffffffffffffff6 < sVar4) {
                    /* WARNING: Subroutine does not return */
        FUN_100009bf0();
      }
      if (sVar4 < 0x17) {
        local_70 = CONCAT17((char)sVar4,(undefined7)local_70);
      }
      else {
        uVar1 = (sVar4 & 0x7ffffffffffffff8) + 8;
        uVar2 = 0x19;
        if (uVar1 != 0x18) {
          uVar2 = uVar1;
        }
        ppuVar7 = operator_new(uVar2);
        local_70 = uVar2 | 0x8000000000000000;
        local_80 = (undefined1 *)ppuVar7;
        sStack_78 = sVar4;
      }
      _memmove(ppuVar7,pcVar11,sVar4);
      *(undefined1 *)((long)ppuVar7 + sVar4) = 0;
      uVar8 = (**(code **)(*plVar10 + 0x108))(plVar10,&local_80,&local_68);
      if ((long)local_70 < 0) {
        operator_delete(local_80);
      }
      if ((long)local_58 < 0) {
        operator_delete(local_68);
      }
      return uVar8;
    }
  }
                    /* WARNING: Subroutine does not return */
  FUN_100009bf0();
}



