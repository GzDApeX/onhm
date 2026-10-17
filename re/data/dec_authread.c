// ==== SendAuthenticatedRead @ 1007c61bc ====

/* XPlayerLib::GLXWebComponent::SendAuthenticatedRead(std::string const&, std::map<std::string,
   std::string, std::less<std::string >, std::allocator<std::pair<std::string const, std::string > >
   > const&) */

undefined8 __thiscall
XPlayerLib::GLXWebComponent::SendAuthenticatedRead
          (GLXWebComponent *this,string *param_1,map *param_2)

{
  ulong uVar1;
  undefined8 uVar2;
  undefined8 *local_50;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 *local_38;
  
  local_48 = 0;
  uStack_40 = 0;
  local_50 = &local_48;
  uVar1 = FUN_1007cff70(this + 0x20,param_1,param_2,&local_50);
  if ((uVar1 & 1) == 0) {
    *(undefined4 *)(this + 0x68) = 0;
    std::string::assign((char *)(this + 0x98));
    uVar2 = 1;
    this[0x119] = (GLXWebComponent)0x1;
  }
  else {
    uVar2 = GLXHttp::SendByGet(*(GLXHttp **)(this + 0x90),param_1,param_2,(map *)&local_50);
  }
  local_38 = &local_48;
  FUN_1000807f0(&local_38,local_48);
  return uVar2;
}



// ==== SendGetConsumedInfo @ 1007c9780 ====

/* XPlayerLib::GLXWebComponent::SendGetConsumedInfo(std::string const&, std::string const&,
   std::string const&) */

undefined8 __thiscall
XPlayerLib::GLXWebComponent::SendGetConsumedInfo
          (GLXWebComponent *this,string *param_1,string *param_2,string *param_3)

{
  ulong uVar1;
  ulong uVar2;
  size_t sVar3;
  char *pcVar4;
  undefined8 ****ppppuVar5;
  undefined8 uVar6;
  undefined8 ***local_140;
  size_t sStack_138;
  undefined8 local_130;
  undefined8 **local_128 [2];
  char local_111;
  undefined8 ***local_110;
  size_t sStack_108;
  ulong local_100;
  undefined8 **local_f8;
  undefined8 *local_f0;
  undefined8 uStack_e8;
  undefined8 ***local_e0;
  size_t sStack_d8;
  undefined8 local_d0;
  void *local_c8;
  undefined8 local_c0;
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined8 local_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  undefined8 local_80;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_f0 = (undefined8 *)0x0;
  uStack_e8 = 0;
  local_f8 = &local_f0;
  FUN_1007df120(&local_e0,"action","getconsumedinfo");
  local_128[0] = &local_f8;
  FUN_10070be54(local_128,&local_e0,&local_e0);
  if (uStack_b8 < 0) {
    operator_delete(local_c8);
  }
  if ((long)local_d0 < 0) {
    operator_delete(local_e0);
  }
  FUN_1007ad0a4(&local_e0,"ggi",param_2);
  local_128[0] = &local_f8;
  FUN_10070be54(local_128,&local_e0,&local_e0);
  if (uStack_b8 < 0) {
    operator_delete(local_c8);
  }
  if ((long)local_d0 < 0) {
    operator_delete(local_e0);
  }
  FUN_1007de270(&local_e0,"user",param_1);
  local_128[0] = &local_f8;
  FUN_10070be54(local_128,&local_e0,&local_e0);
  if (uStack_b8 < 0) {
    operator_delete(local_c8);
  }
  if ((long)local_d0 < 0) {
    operator_delete(local_e0);
  }
  FUN_1007ad0a4(&local_e0,"mac",param_3);
  local_128[0] = &local_f8;
  FUN_10070be54(local_128,&local_e0,&local_e0);
  if (uStack_b8._7_1_ < '\0') {
    operator_delete(local_c8);
    if (-1 < local_d0._7_1_) goto LAB_1007c98bc;
  }
  else if (-1 < (long)local_d0) goto LAB_1007c98bc;
  operator_delete(local_e0);
LAB_1007c98bc:
  XP_API_GET_RANDOM((char *)0x0);
  uStack_78 = 0;
  local_80 = 0;
  uStack_68 = 0;
  uStack_70 = 0;
  uStack_98 = 0;
  local_a0 = 0;
  uStack_88 = 0;
  uStack_90 = 0;
  uStack_b8 = 0;
  local_c0 = 0;
  uStack_a8 = 0;
  uStack_b0 = 0;
  sStack_d8 = 0;
  local_e0 = (undefined8 ***)0x0;
  local_c8 = (void *)0x0;
  local_d0 = 0;
  _sprintf((char *)&local_e0,"%d");
  sVar3 = _strlen((char *)&local_e0);
  if (0x7ffffffffffffff6 < sVar3) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (sVar3 < 0x17) {
    local_130 = CONCAT17((char)sVar3,(undefined7)local_130);
    ppppuVar5 = &local_140;
  }
  else {
    uVar1 = (sVar3 & 0x7ffffffffffffff8) + 8;
    uVar2 = 0x19;
    if (uVar1 != 0x18) {
      uVar2 = uVar1;
    }
    ppppuVar5 = operator_new(uVar2);
    local_130 = uVar2 | 0x8000000000000000;
    local_140 = ppppuVar5;
    sStack_138 = sVar3;
  }
  _memcpy(ppppuVar5,&local_e0,sVar3);
  *(undefined1 *)((long)ppppuVar5 + sVar3) = 0;
  local_111 = '\x06';
  local_128[0] = (undefined8 **)CONCAT17(local_128[0]._7_1_,0x6d6f646e6172);
  sStack_108 = sStack_138;
  local_110 = local_140;
  local_100 = local_130;
  local_e0 = &local_f8;
  FUN_10070be54(&local_e0,local_128,local_128);
  if ((long)local_100 < 0) {
    operator_delete(local_110);
  }
  if (local_111 < '\0') {
    operator_delete(local_128[0]);
  }
  *(undefined4 *)(this + 0x140) = 0xc;
  pcVar4 = (char *)ServerConfig::GetWebAPIUrl();
  sVar3 = _strlen(pcVar4);
  if (0x7ffffffffffffff6 < sVar3) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (sVar3 < 0x17) {
    local_d0 = CONCAT17((char)sVar3,(undefined7)local_d0);
    ppppuVar5 = &local_e0;
  }
  else {
    uVar1 = (sVar3 & 0x7ffffffffffffff8) + 8;
    uVar2 = 0x19;
    if (uVar1 != 0x18) {
      uVar2 = uVar1;
    }
    ppppuVar5 = operator_new(uVar2);
    local_d0 = uVar2 | 0x8000000000000000;
    local_e0 = ppppuVar5;
    sStack_d8 = sVar3;
  }
  _memmove(ppppuVar5,pcVar4,sVar3);
  *(undefined1 *)((long)ppppuVar5 + sVar3) = 0;
  uVar6 = SendByGet(this,(string *)&local_e0,(map *)&local_f8,false);
  if ((long)local_d0 < 0) {
    operator_delete(local_e0);
  }
  local_e0 = (undefined8 ***)&local_f0;
  FUN_1000807f0(&local_e0,local_f0);
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return uVar6;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ==== SendGetUserCharactor @ 1007c77a8 ====

/* XPlayerLib::GLXWebComponent::SendGetUserCharactor(std::string const&, std::string const&,
   std::string const&) */

undefined8 __thiscall
XPlayerLib::GLXWebComponent::SendGetUserCharactor
          (GLXWebComponent *this,string *param_1,string *param_2,string *param_3)

{
  ulong uVar1;
  ulong uVar2;
  size_t sVar3;
  char *pcVar4;
  undefined8 ****ppppuVar5;
  undefined8 uVar6;
  undefined8 ***local_140;
  size_t sStack_138;
  undefined8 local_130;
  undefined8 **local_128 [2];
  char local_111;
  undefined8 ***local_110;
  size_t sStack_108;
  ulong local_100;
  undefined8 **local_f8;
  undefined8 *local_f0;
  undefined8 uStack_e8;
  undefined8 ***local_e0;
  size_t sStack_d8;
  undefined8 local_d0;
  void *local_c8;
  undefined8 local_c0;
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined8 local_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  undefined8 local_80;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_f0 = (undefined8 *)0x0;
  uStack_e8 = 0;
  local_f8 = &local_f0;
  FUN_1007deb30(&local_e0,"action","getusercharacter");
  local_128[0] = &local_f8;
  FUN_10070be54(local_128,&local_e0,&local_e0);
  if (uStack_b8 < 0) {
    operator_delete(local_c8);
  }
  if ((long)local_d0 < 0) {
    operator_delete(local_e0);
  }
  FUN_1007ad0a4(&local_e0,"ggi",param_1);
  local_128[0] = &local_f8;
  FUN_10070be54(local_128,&local_e0,&local_e0);
  if (uStack_b8 < 0) {
    operator_delete(local_c8);
  }
  if ((long)local_d0 < 0) {
    operator_delete(local_e0);
  }
  FUN_1007de270(&local_e0,"user",param_2);
  local_128[0] = &local_f8;
  FUN_10070be54(local_128,&local_e0,&local_e0);
  if (uStack_b8 < 0) {
    operator_delete(local_c8);
  }
  if ((long)local_d0 < 0) {
    operator_delete(local_e0);
  }
  FUN_1007de680(&local_e0,"language",param_3);
  local_128[0] = &local_f8;
  FUN_10070be54(local_128,&local_e0,&local_e0);
  if (uStack_b8._7_1_ < '\0') {
    operator_delete(local_c8);
    if (-1 < local_d0._7_1_) goto LAB_1007c78e4;
  }
  else if (-1 < (long)local_d0) goto LAB_1007c78e4;
  operator_delete(local_e0);
LAB_1007c78e4:
  XP_API_GET_RANDOM((char *)0x0);
  uStack_78 = 0;
  local_80 = 0;
  uStack_68 = 0;
  uStack_70 = 0;
  uStack_98 = 0;
  local_a0 = 0;
  uStack_88 = 0;
  uStack_90 = 0;
  uStack_b8 = 0;
  local_c0 = 0;
  uStack_a8 = 0;
  uStack_b0 = 0;
  sStack_d8 = 0;
  local_e0 = (undefined8 ***)0x0;
  local_c8 = (void *)0x0;
  local_d0 = 0;
  _sprintf((char *)&local_e0,"%d");
  sVar3 = _strlen((char *)&local_e0);
  if (0x7ffffffffffffff6 < sVar3) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (sVar3 < 0x17) {
    local_130 = CONCAT17((char)sVar3,(undefined7)local_130);
    ppppuVar5 = &local_140;
  }
  else {
    uVar1 = (sVar3 & 0x7ffffffffffffff8) + 8;
    uVar2 = 0x19;
    if (uVar1 != 0x18) {
      uVar2 = uVar1;
    }
    ppppuVar5 = operator_new(uVar2);
    local_130 = uVar2 | 0x8000000000000000;
    local_140 = ppppuVar5;
    sStack_138 = sVar3;
  }
  _memcpy(ppppuVar5,&local_e0,sVar3);
  *(undefined1 *)((long)ppppuVar5 + sVar3) = 0;
  local_111 = '\x06';
  local_128[0] = (undefined8 **)CONCAT17(local_128[0]._7_1_,0x6d6f646e6172);
  sStack_108 = sStack_138;
  local_110 = local_140;
  local_100 = local_130;
  local_e0 = &local_f8;
  FUN_10070be54(&local_e0,local_128,local_128);
  if ((long)local_100 < 0) {
    operator_delete(local_110);
  }
  if (local_111 < '\0') {
    operator_delete(local_128[0]);
  }
  *(undefined4 *)(this + 0x140) = 7;
  pcVar4 = (char *)ServerConfig::GetWebAPIUrl();
  sVar3 = _strlen(pcVar4);
  if (0x7ffffffffffffff6 < sVar3) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (sVar3 < 0x17) {
    local_d0 = CONCAT17((char)sVar3,(undefined7)local_d0);
    ppppuVar5 = &local_e0;
  }
  else {
    uVar1 = (sVar3 & 0x7ffffffffffffff8) + 8;
    uVar2 = 0x19;
    if (uVar1 != 0x18) {
      uVar2 = uVar1;
    }
    ppppuVar5 = operator_new(uVar2);
    local_d0 = uVar2 | 0x8000000000000000;
    local_e0 = ppppuVar5;
    sStack_d8 = sVar3;
  }
  _memmove(ppppuVar5,pcVar4,sVar3);
  *(undefined1 *)((long)ppppuVar5 + sVar3) = 0;
  uVar6 = SendByGet(this,(string *)&local_e0,(map *)&local_f8,false);
  if ((long)local_d0 < 0) {
    operator_delete(local_e0);
  }
  local_e0 = (undefined8 ***)&local_f0;
  FUN_1000807f0(&local_e0,local_f0);
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return uVar6;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ==== SendGetServerInfo @ 1007cf88c ====

/* XPlayerLib::GLXWebComponent::SendGetServerInfo(std::string const&, std::string const&) */

undefined8 __thiscall
XPlayerLib::GLXWebComponent::SendGetServerInfo
          (GLXWebComponent *this,string *param_1,string *param_2)

{
  ulong uVar1;
  ulong uVar2;
  char *pcVar3;
  size_t sVar4;
  undefined8 **ppuVar5;
  undefined8 uVar6;
  undefined8 *local_90;
  size_t sStack_88;
  undefined8 local_80;
  void *local_78;
  char local_61;
  undefined8 *local_60;
  undefined8 local_58;
  undefined8 uStack_50;
  undefined8 **local_48;
  
  ppuVar5 = &local_90;
  local_58 = 0;
  uStack_50 = 0;
  local_60 = &local_58;
  FUN_1007df710(&local_90,"action","getserverinfo");
  local_48 = &local_60;
  FUN_10070be54(&local_48,&local_90,&local_90);
  if (local_61 < '\0') {
    operator_delete(local_78);
  }
  if ((long)local_80 < 0) {
    operator_delete(local_90);
  }
  FUN_1007ad0a4(&local_90,"ggi",param_1);
  local_48 = &local_60;
  FUN_10070be54(&local_48,&local_90,&local_90);
  if (local_61 < '\0') {
    operator_delete(local_78);
  }
  if ((long)local_80 < 0) {
    operator_delete(local_90);
  }
  FUN_1007ad0a4(&local_90,"ver",param_2);
  local_48 = &local_60;
  FUN_10070be54(&local_48,&local_90,&local_90);
  if (local_61 < '\0') {
    operator_delete(local_78);
  }
  if ((long)local_80 < 0) {
    operator_delete(local_90);
  }
  *(undefined4 *)(this + 0x140) = 0x22;
  pcVar3 = (char *)ServerConfig::GetWebAPIUrl();
  sVar4 = _strlen(pcVar3);
  if (sVar4 < 0x7ffffffffffffff7) {
    if (sVar4 < 0x17) {
      local_80 = CONCAT17((char)sVar4,(undefined7)local_80);
    }
    else {
      uVar1 = (sVar4 & 0x7ffffffffffffff8) + 8;
      uVar2 = 0x19;
      if (uVar1 != 0x18) {
        uVar2 = uVar1;
      }
      ppuVar5 = operator_new(uVar2);
      local_80 = uVar2 | 0x8000000000000000;
      local_90 = ppuVar5;
      sStack_88 = sVar4;
    }
    _memmove(ppuVar5,pcVar3,sVar4);
    *(undefined1 *)((long)ppuVar5 + sVar4) = 0;
    uVar6 = SendByGet(this,(string *)&local_90,(map *)&local_60,false);
    if ((long)local_80 < 0) {
      operator_delete(local_90);
    }
    local_90 = &local_58;
    FUN_1000807f0(&local_90,local_58);
    return uVar6;
  }
                    /* WARNING: Subroutine does not return */
  FUN_100009bf0();
}



