// ==== AcceptIOSStartupPolicy @ 10007f790 ====

/* WebSession::AcceptIOSStartupPolicy(std::map<std::string, std::string, std::less<std::string >,
   std::allocator<std::pair<std::string const, std::string > > > const&) */

undefined8 __thiscall WebSession::AcceptIOSStartupPolicy(WebSession *this,map *param_1)

{
  WebSession *pWVar1;
  ulong uVar2;
  ulong uVar3;
  long lVar4;
  int iVar5;
  WebSession *pWVar6;
  undefined8 uVar7;
  size_t sVar8;
  undefined8 ***pppuVar9;
  uint uVar10;
  WebSession *pWVar11;
  char *pcVar12;
  undefined8 **local_58;
  ulong local_50;
  undefined8 local_48;
  
  pWVar1 = this + 0x508;
  if (pWVar1 == (WebSession *)param_1) goto LAB_10007f820;
  if (*(long *)(this + 0x518) == 0) {
    pWVar6 = (WebSession *)FUN_100080870(pWVar1,*(undefined8 *)(param_1 + 8),pWVar1);
    pWVar11 = this + 0x510;
    *(WebSession **)(this + 0x510) = pWVar6;
    if (pWVar6 != (WebSession *)0x0) {
      *(WebSession **)(pWVar6 + 0x10) = pWVar11;
      goto LAB_10007f808;
    }
  }
  else {
    pWVar6 = (WebSession *)
             FUN_1000806f8(pWVar1,*(undefined8 *)(this + 0x510),*(undefined8 *)(param_1 + 8),pWVar1)
    ;
    *(WebSession **)(this + 0x510) = pWVar6;
    if (pWVar6 == (WebSession *)0x0) {
      pWVar11 = this + 0x510;
    }
    else {
LAB_10007f808:
      do {
        pWVar11 = pWVar6;
        pWVar6 = *(WebSession **)pWVar11;
      } while (*(WebSession **)pWVar11 != (WebSession *)0x0);
    }
  }
  *(WebSession **)(this + 0x508) = pWVar11;
  *(undefined8 *)(this + 0x518) = *(undefined8 *)(param_1 + 0x10);
LAB_10007f820:
  this[0x520] = (WebSession)0x1;
  local_48._7_1_ = '\b';
  local_58 = (undefined8 ***)0x625f63696c627570;
  local_50 = local_50 & 0xffffffffffffff00;
  iVar5 = FUN_10007faf4(pWVar1,&local_58,0x30e0a,1);
  if ((char)local_48._7_1_ < '\0') {
    operator_delete(local_58);
  }
  this[0x520] = (WebSession)(iVar5 == 0);
  if ((iVar5 == 2) && (iVar5 = onhm_ios_auth::IsVersionRejected(), iVar5 == 0)) {
    if (((*PTR_instance_100f7cea0 & 1) == 0) &&
       (iVar5 = ___cxa_guard_acquire(PTR_instance_100f7cea0), iVar5 != 0)) {
      XPlayerLib::ServerConfig::ServerConfig((ServerConfig *)PTR_instance_100f7ddc8);
      ___cxa_atexit(XPlayerLib::ServerConfig::~ServerConfig,PTR_instance_100f7ddc8,0x100000000);
      ___cxa_guard_release(PTR_instance_100f7cea0);
    }
    lVar4 = 0;
    if (*(int *)(this + 0x310) - 3U < 3) {
      lVar4 = (ulong)(*(int *)(this + 0x310) - 3U) + 1;
    }
    pcVar12 = (&PTR_s_https___b_api_worldofchaos_is_op_100e71398)[lVar4 * 7];
    sVar8 = _strlen(pcVar12);
    if (0x7ffffffffffffff6 < sVar8) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar8 < 0x17) {
      local_48 = CONCAT17((char)sVar8,(undefined7)local_48);
      pppuVar9 = &local_58;
    }
    else {
      uVar2 = (sVar8 & 0x7ffffffffffffff8) + 8;
      uVar3 = 0x19;
      if (uVar2 != 0x18) {
        uVar3 = uVar2;
      }
      pppuVar9 = operator_new(uVar3);
      local_48 = uVar3 | 0x8000000000000000;
      local_58 = pppuVar9;
      local_50 = sVar8;
    }
    _memmove(pppuVar9,pcVar12,sVar8);
    *(undefined1 *)((long)pppuVar9 + sVar8) = 0;
    XPlayerLib::ServerConfig::m_isUCBuild = 1;
    uVar10 = (uint)(char)local_48._7_1_;
    sVar8 = local_50;
    if (-1 < (int)uVar10) {
      sVar8 = (ulong)local_48._7_1_;
    }
    if (sVar8 != 0) {
      std::string::operator=((string *)&XPlayerLib::ServerConfig::m_UCWebUrl,(string *)&local_58);
      uVar10 = (uint)local_48._7_1_;
    }
    if ((uVar10 >> 7 & 1) != 0) {
      operator_delete(local_58);
    }
    uVar7 = 1;
    this[0x308] = (WebSession)0x1;
    *(undefined2 *)(this + 0x30b) = 0x100;
  }
  else {
    uVar7 = 0;
    this[0x30c] = (WebSession)0x0;
    this[0x308] = (WebSession)0x0;
  }
  return uVar7;
}



