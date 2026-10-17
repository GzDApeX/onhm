// ==== HandleGetLobbyInfo @ 1007d1994 ====

/* WARNING: Removing unreachable block (ram,0x0001007d2128) */
/* WARNING: Removing unreachable block (ram,0x0001007d1eb8) */
/* WARNING: Removing unreachable block (ram,0x0001007d2080) */
/* WARNING: Removing unreachable block (ram,0x0001007d2118) */
/* WARNING: Removing unreachable block (ram,0x0001007d20b0) */
/* XPlayerLib::GLXWebComponent::HandleGetLobbyInfo() */

void __thiscall XPlayerLib::GLXWebComponent::HandleGetLobbyInfo(GLXWebComponent *this)

{
  bool bVar1;
  undefined8 *puVar2;
  short sVar3;
  char *pcVar4;
  int iVar5;
  ulong uVar6;
  Value *pVVar7;
  undefined ***pppuVar8;
  long lVar9;
  undefined8 *puVar10;
  char *local_300;
  long lStack_2f8;
  long local_2f0;
  char *local_2e0;
  long lStack_2d8;
  long local_2d0;
  char *local_2c0;
  long lStack_2b8;
  long local_2b0;
  char *local_2a0;
  long lStack_298;
  long local_290;
  char *local_280;
  long lStack_278;
  undefined8 local_270;
  Value aVStack_268 [24];
  void *local_250;
  undefined8 *local_248;
  undefined8 *local_240;
  undefined8 local_230;
  undefined8 local_228;
  undefined1 auStack_220 [48];
  void *local_1f0;
  char local_1d9;
  void *local_1b0;
  char local_199;
  undefined **local_190 [3];
  void *local_178;
  char local_161;
  void *local_158 [2];
  char local_141;
  void *local_140 [2];
  char local_129;
  char *local_120;
  long lStack_118;
  undefined7 local_110;
  char cStack_109;
  short local_108;
  char *local_100;
  long lStack_f8;
  undefined7 local_f0;
  char cStack_e9;
  void *local_e8 [2];
  char local_d1;
  undefined **local_d0 [7];
  string local_98 [24];
  string local_80 [32];
  char *local_60;
  long lStack_58;
  long local_50;
  short local_48;
  undefined8 *puVar11;
  
  FUN_10008058c(local_d0,0,3);
  local_d0[0] = &PTR_FUN_100eec358;
  local_60 = (char *)0x0;
  lStack_58 = 0;
  local_50 = 0;
  std::string::assign((char *)&local_60);
  local_48 = 0;
  FUN_1007dc7d8(local_190,0);
  Json::Reader::Reader((Reader *)&local_250);
  Json::Value::Value(aVStack_268,0);
  uVar6 = Json::Reader::parse((Reader *)&local_250,(string *)(this + 0x98),aVStack_268,true);
  if ((uVar6 & 1) == 0) goto LAB_1007d1f2c;
  pVVar7 = (Value *)Json::Value::operator[](aVStack_268,"domain");
  uVar6 = Json::Value::isNull(pVVar7);
  if ((uVar6 & 1) == 0) {
    Json::Value::operator[](aVStack_268,"domain");
    Json::Value::asString();
    if (local_270 < 0) {
      FUN_10000f614(&local_2a0,local_280,lStack_278);
    }
    else {
      lStack_298 = lStack_278;
      local_2a0 = local_280;
      local_290 = local_270;
    }
    std::string::operator=((string *)&local_60,(string *)&local_2a0);
    if (local_290 < 0) {
      operator_delete(local_2a0);
      if (local_270 < 0) goto LAB_1007d1ac0;
LAB_1007d1a9c:
      lStack_2b8 = lStack_278;
      local_2c0 = local_280;
      local_2b0 = local_270;
    }
    else {
      if (-1 < local_270) goto LAB_1007d1a9c;
LAB_1007d1ac0:
      FUN_10000f614(&local_2c0,local_280,lStack_278);
    }
    std::string::operator=((string *)&local_120,(string *)&local_2c0);
    if (local_2b0 < 0) {
      operator_delete(local_2c0);
    }
    if (local_270 < 0) {
      operator_delete(local_280);
    }
  }
  pVVar7 = (Value *)Json::Value::operator[](aVStack_268,"port");
  uVar6 = Json::Value::isNull(pVVar7);
  if ((uVar6 & 1) == 0) {
    Json::Value::operator[](aVStack_268,"port");
    Json::Value::asString();
    pcVar4 = local_280;
    if (local_270 < 0) {
      iVar5 = _atoi(local_280);
      local_48 = (short)iVar5;
      iVar5 = _atoi(pcVar4);
      local_108 = (short)iVar5;
      operator_delete(pcVar4);
    }
    else {
      iVar5 = _atoi((char *)&local_280);
      local_48 = (short)iVar5;
      iVar5 = _atoi((char *)&local_280);
      local_108 = (short)iVar5;
    }
  }
  pVVar7 = (Value *)Json::Value::operator[](aVStack_268,"token");
  uVar6 = Json::Value::isNull(pVVar7);
  if ((uVar6 & 1) == 0) {
    Json::Value::operator[](aVStack_268,"token");
    Json::Value::asString();
    if (local_270 < 0) {
      FUN_10000f614(&local_2e0,local_280,lStack_278);
    }
    else {
      lStack_2d8 = lStack_278;
      local_2e0 = local_280;
      local_2d0 = local_270;
    }
    std::string::operator=((string *)&local_100,(string *)&local_2e0);
    if (local_2d0 < 0) {
      operator_delete(local_2e0);
    }
    if (local_270 < 0) {
      operator_delete(local_280);
    }
  }
  pVVar7 = (Value *)Json::Value::operator[](aVStack_268,"status");
  uVar6 = Json::Value::isNull(pVVar7);
  if ((uVar6 & 1) == 0) {
    Json::Value::operator[](aVStack_268,"status");
    Json::Value::asString();
    std::string::operator=((string *)local_158,(string *)&local_280);
    if (local_270 < 0) {
      operator_delete(local_280);
    }
  }
  pVVar7 = (Value *)Json::Value::operator[](aVStack_268,"msg");
  uVar6 = Json::Value::isNull(pVVar7);
  if ((uVar6 & 1) == 0) {
    Json::Value::operator[](aVStack_268,"msg");
    Json::Value::asString();
    std::string::operator=((string *)local_140,(string *)&local_280);
    if (local_270 < 0) {
      operator_delete(local_280);
    }
  }
  pVVar7 = (Value *)Json::Value::operator[](aVStack_268,"error");
  uVar6 = Json::Value::isNull(pVVar7);
  if ((uVar6 & 1) == 0) {
    Json::Value::operator[](aVStack_268,"error");
    Json::Value::asString();
    std::string::operator=(local_98,(string *)&local_280);
    if (local_270 < 0) {
      operator_delete(local_280);
    }
  }
  pVVar7 = (Value *)Json::Value::operator[](aVStack_268,"message");
  uVar6 = Json::Value::isNull(pVVar7);
  if ((uVar6 & 1) == 0) {
    Json::Value::operator[](aVStack_268,"message");
    Json::Value::asString();
    std::string::operator=(local_80,(string *)&local_280);
    if (local_270 < 0) {
      operator_delete(local_280);
    }
  }
  pVVar7 = (Value *)Json::Value::operator[](aVStack_268,"expire");
  uVar6 = Json::Value::isNull(pVVar7);
  if ((uVar6 & 1) == 0) {
    Json::Value::operator[](aVStack_268,"expire");
    Json::Value::asString();
    if (local_270 < 0) {
      FUN_10000f614(&local_300,local_280,lStack_278);
    }
    else {
      lStack_2f8 = lStack_278;
      local_300 = local_280;
      local_2f0 = local_270;
    }
    std::string::operator=((string *)local_e8,(string *)&local_300);
    if (local_2f0 < 0) {
      operator_delete(local_300);
    }
    if (-1 < local_270) goto LAB_1007d1dcc;
    operator_delete(local_280);
    if (cStack_e9 < '\0') goto LAB_1007d1e0c;
LAB_1007d1dd4:
    lStack_278 = lStack_f8;
    local_280 = local_100;
    local_270 = CONCAT17(cStack_e9,local_f0);
  }
  else {
LAB_1007d1dcc:
    if (-1 < cStack_e9) goto LAB_1007d1dd4;
LAB_1007d1e0c:
    FUN_10000f614(&local_280,local_100,lStack_f8);
  }
  lVar9 = lStack_278;
  if (local_270 < 0) {
    operator_delete(local_280);
    if (lVar9 == 0) goto LAB_1007d1e54;
LAB_1007d1e28:
    if (cStack_109 < '\0') {
      FUN_10000f614(&local_280,local_120,lStack_118);
    }
    else {
      lStack_278 = lStack_118;
      local_280 = local_120;
      local_270 = CONCAT17(cStack_109,local_110);
    }
    sVar3 = local_108;
    if (-1 < local_270) {
      if (local_270._7_1_ != '\0') {
        pppuVar8 = local_190;
        goto joined_r0x0001007d1e90;
      }
LAB_1007d1f08:
      pppuVar8 = local_190;
      goto LAB_1007d1f1c;
    }
    if (lStack_278 == 0) {
      operator_delete(local_280);
      goto LAB_1007d1f08;
    }
    operator_delete(local_280);
    pppuVar8 = local_190;
joined_r0x0001007d1e90:
    if (sVar3 == 0) goto LAB_1007d1f1c;
  }
  else {
    if (local_270._7_1_ != '\0') goto LAB_1007d1e28;
LAB_1007d1e54:
    sVar3 = local_48;
    lStack_278 = lStack_58;
    local_280 = local_60;
    local_270 = local_50;
    lVar9 = local_270;
    local_270._7_1_ = (char)((ulong)local_50 >> 0x38);
    local_270 = lVar9;
    if (-1 < local_50) {
      bVar1 = local_270._7_1_ == '\0';
      if (bVar1) goto LAB_1007d1f18;
      pppuVar8 = local_d0;
      local_270 = local_50;
      goto joined_r0x0001007d1e90;
    }
    if (lStack_58 != 0) {
      operator_delete(local_60);
      pppuVar8 = local_d0;
      goto joined_r0x0001007d1e90;
    }
    operator_delete(local_60);
LAB_1007d1f18:
    pppuVar8 = local_d0;
LAB_1007d1f1c:
    *(undefined4 *)(pppuVar8 + 2) = 1;
  }
  FUN_100792bd8(this);
LAB_1007d1f2c:
  Json::Value::~Value(aVStack_268);
  if (local_199 < '\0') {
    operator_delete(local_1b0);
  }
  if (local_1d9 < '\0') {
    operator_delete(local_1f0);
  }
  FUN_100080404(auStack_220);
  local_228 = 0;
  lVar9 = (long)local_240 - (long)local_248;
  puVar2 = local_240;
  while (uVar6 = lVar9 >> 3, local_240 = puVar2, 2 < uVar6) {
    operator_delete((void *)*local_248);
    local_248 = local_248 + 1;
    puVar2 = local_240;
    lVar9 = (long)local_240 - (long)local_248;
  }
  if (uVar6 == 1) {
    local_230 = 0x100;
  }
  else if (uVar6 == 2) {
    local_230 = 0x200;
  }
  puVar10 = local_248;
  if (local_248 != puVar2) {
    do {
      puVar11 = puVar10 + 1;
      operator_delete((void *)*puVar10);
      puVar10 = puVar11;
    } while (puVar11 != puVar2);
    if ((long)local_248 - (long)local_240 != 0) {
      local_240 = (undefined8 *)
                  ((long)local_240 + (((long)local_248 - (long)local_240) + 7U & 0xfffffffffffffff8)
                  );
    }
  }
  if (local_250 != (void *)0x0) {
    operator_delete(local_250);
  }
  local_190[0] = &PTR_FUN_100eec390;
  if (local_d1 < '\0') {
    operator_delete(local_e8[0]);
  }
  if (cStack_e9 < '\0') {
    operator_delete(local_100);
  }
  if (cStack_109 < '\0') {
    operator_delete(local_120);
  }
  local_190[0] = &PTR_FUN_100e714e0;
  if (local_129 < '\0') {
    operator_delete(local_140[0]);
  }
  if (local_141 < '\0') {
    operator_delete(local_158[0]);
  }
  local_190[0] = &PTR_FUN_100e71030;
  if (local_161 < '\0') {
    operator_delete(local_178);
  }
  return;
}



// ==== SendGetLobbyInfo @ 1007c694c ====

/* XPlayerLib::GLXWebComponent::SendGetLobbyInfo(std::string const&, std::string const&, std::string
   const&, std::string const&, std::string const&, std::string const&) */

undefined8 __thiscall
XPlayerLib::GLXWebComponent::SendGetLobbyInfo
          (GLXWebComponent *this,string *param_1,string *param_2,string *param_3,string *param_4,
          string *param_5,string *param_6)

{
  ulong uVar1;
  ulong uVar2;
  size_t sVar3;
  char *pcVar4;
  undefined8 ****ppppuVar5;
  undefined8 uVar6;
  undefined8 ***local_150;
  size_t sStack_148;
  undefined8 local_140;
  undefined8 **local_138 [2];
  char local_121;
  undefined8 ***local_120;
  size_t sStack_118;
  ulong local_110;
  undefined8 **local_108;
  undefined8 *local_100;
  undefined8 uStack_f8;
  undefined8 ***local_f0;
  size_t sStack_e8;
  undefined8 local_e0;
  void *local_d8;
  undefined8 local_d0;
  undefined8 uStack_c8;
  undefined8 uStack_c0;
  undefined8 uStack_b8;
  undefined8 local_b0;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined8 uStack_98;
  undefined8 local_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  undefined8 uStack_78;
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_100 = (undefined8 *)0x0;
  uStack_f8 = 0;
  local_108 = &local_100;
  FUN_1007de130(&local_f0,"action","getlobbyinfo");
  local_138[0] = &local_108;
  FUN_10070be54(local_138,&local_f0,&local_f0);
  if (uStack_c8 < 0) {
    operator_delete(local_d8);
  }
  if ((long)local_e0 < 0) {
    operator_delete(local_f0);
  }
  FUN_1007ad0a4(&local_f0,"ggi",param_1);
  local_138[0] = &local_108;
  FUN_10070be54(local_138,&local_f0,&local_f0);
  if (uStack_c8 < 0) {
    operator_delete(local_d8);
  }
  if ((long)local_e0 < 0) {
    operator_delete(local_f0);
  }
  FUN_1007de270(&local_f0,"user",param_2);
  local_138[0] = &local_108;
  FUN_10070be54(local_138,&local_f0,&local_f0);
  if (uStack_c8 < 0) {
    operator_delete(local_d8);
  }
  if ((long)local_e0 < 0) {
    operator_delete(local_f0);
  }
  FUN_1007ad0a4(&local_f0,"mac",param_3);
  local_138[0] = &local_108;
  FUN_10070be54(local_138,&local_f0,&local_f0);
  if (uStack_c8 < 0) {
    operator_delete(local_d8);
  }
  if ((long)local_e0 < 0) {
    operator_delete(local_f0);
  }
  FUN_1007ad0a4(&local_f0,"ver",param_4);
  local_138[0] = &local_108;
  FUN_10070be54(local_138,&local_f0,&local_f0);
  if (uStack_c8._7_1_ < '\0') {
    operator_delete(local_d8);
    if (-1 < local_e0._7_1_) goto LAB_1007c6ad4;
  }
  else if (-1 < (long)local_e0) goto LAB_1007c6ad4;
  operator_delete(local_f0);
LAB_1007c6ad4:
  XP_API_GET_RANDOM((char *)0x0);
  uStack_88 = 0;
  local_90 = 0;
  uStack_78 = 0;
  uStack_80 = 0;
  uStack_a8 = 0;
  local_b0 = 0;
  uStack_98 = 0;
  uStack_a0 = 0;
  uStack_c8 = 0;
  local_d0 = 0;
  uStack_b8 = 0;
  uStack_c0 = 0;
  sStack_e8 = 0;
  local_f0 = (undefined8 ***)0x0;
  local_d8 = (void *)0x0;
  local_e0 = 0;
  _sprintf((char *)&local_f0,"%d");
  sVar3 = _strlen((char *)&local_f0);
  if (0x7ffffffffffffff6 < sVar3) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (sVar3 < 0x17) {
    local_140 = CONCAT17((char)sVar3,(undefined7)local_140);
    ppppuVar5 = &local_150;
  }
  else {
    uVar1 = (sVar3 & 0x7ffffffffffffff8) + 8;
    uVar2 = 0x19;
    if (uVar1 != 0x18) {
      uVar2 = uVar1;
    }
    ppppuVar5 = operator_new(uVar2);
    local_140 = uVar2 | 0x8000000000000000;
    local_150 = ppppuVar5;
    sStack_148 = sVar3;
  }
  _memcpy(ppppuVar5,&local_f0,sVar3);
  *(undefined1 *)((long)ppppuVar5 + sVar3) = 0;
  local_121 = '\x06';
  local_138[0] = (undefined8 **)CONCAT17(local_138[0]._7_1_,0x6d6f646e6172);
  sStack_118 = sStack_148;
  local_120 = local_150;
  local_110 = local_140;
  local_f0 = &local_108;
  FUN_10070be54(&local_f0,local_138,local_138);
  if ((long)local_110 < 0) {
    operator_delete(local_120);
  }
  if (local_121 < '\0') {
    operator_delete(local_138[0]);
  }
  FUN_1007de360(&local_f0,"region",param_5);
  local_138[0] = &local_108;
  FUN_10070be54(local_138,&local_f0,&local_f0);
  if (uStack_c8 < 0) {
    operator_delete(local_d8);
  }
  if ((long)local_e0 < 0) {
    operator_delete(local_f0);
  }
  FUN_1007de450(&local_f0,"world",param_6);
  local_138[0] = &local_108;
  FUN_10070be54(local_138,&local_f0,&local_f0);
  if (uStack_c8 < 0) {
    operator_delete(local_d8);
  }
  if ((long)local_e0 < 0) {
    operator_delete(local_f0);
  }
  *(undefined4 *)(this + 0x140) = 4;
  pcVar4 = (char *)ServerConfig::GetWebAPIUrl();
  sVar3 = _strlen(pcVar4);
  if (0x7ffffffffffffff6 < sVar3) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (sVar3 < 0x17) {
    local_e0 = CONCAT17((char)sVar3,(undefined7)local_e0);
    ppppuVar5 = &local_f0;
  }
  else {
    uVar1 = (sVar3 & 0x7ffffffffffffff8) + 8;
    uVar2 = 0x19;
    if (uVar1 != 0x18) {
      uVar2 = uVar1;
    }
    ppppuVar5 = operator_new(uVar2);
    local_e0 = uVar2 | 0x8000000000000000;
    local_f0 = ppppuVar5;
    sStack_e8 = sVar3;
  }
  _memmove(ppppuVar5,pcVar4,sVar3);
  *(undefined1 *)((long)ppppuVar5 + sVar3) = 0;
  uVar6 = SendByGet(this,(string *)&local_f0,(map *)&local_108,false);
  if ((long)local_e0 < 0) {
    operator_delete(local_f0);
  }
  local_f0 = (undefined8 ***)&local_100;
  FUN_1000807f0(&local_f0,local_100);
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
    return uVar6;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ==== HandleLobbyInfo @ 10003d14c ====

/* CGameSession::HandleLobbyInfo(int, std::string const&, unsigned short, std::string const&) */

void CGameSession::HandleLobbyInfo(int param_1,string *param_2,ushort param_3,string *param_4)

{
  uint uVar1;
  undefined *puVar2;
  uint uVar3;
  CGameSession *this;
  ulong uVar4;
  undefined8 uVar5;
  char *pcVar6;
  CGameSession *pCVar7;
  string *psVar8;
  CGameSession *pCVar9;
  void *local_250;
  undefined8 uStack_248;
  undefined8 uStack_240;
  undefined8 uStack_238;
  undefined8 local_230;
  undefined8 uStack_228;
  undefined8 uStack_220;
  undefined8 uStack_218;
  undefined8 local_210;
  undefined8 uStack_208;
  undefined8 uStack_200;
  undefined8 uStack_1f8;
  undefined8 local_1f0;
  undefined8 uStack_1e8;
  undefined8 uStack_1e0;
  undefined8 uStack_1d8;
  undefined8 local_1d0;
  undefined8 uStack_1c8;
  undefined8 uStack_1c0;
  undefined8 uStack_1b8;
  undefined8 local_1b0;
  undefined8 uStack_1a8;
  undefined8 uStack_1a0;
  undefined8 uStack_198;
  undefined8 local_190;
  undefined8 uStack_188;
  undefined8 uStack_180;
  undefined8 uStack_178;
  undefined8 local_170;
  undefined8 uStack_168;
  undefined8 uStack_160;
  undefined8 uStack_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined8 uStack_140;
  undefined8 uStack_138;
  undefined8 local_130;
  undefined8 uStack_128;
  undefined8 uStack_120;
  undefined8 uStack_118;
  undefined8 local_110;
  undefined8 uStack_108;
  undefined8 uStack_100;
  undefined8 uStack_f8;
  undefined8 local_f0;
  undefined8 uStack_e8;
  undefined8 uStack_e0;
  undefined8 uStack_d8;
  undefined8 local_d0;
  undefined8 uStack_c8;
  undefined8 uStack_c0;
  undefined8 uStack_b8;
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
  long local_48;
  
  psVar8 = (string *)(ulong)param_3;
  this = (CGameSession *)(ulong)(uint)param_1;
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar3 = _printf("LG::CGameSession::HandleLobbyInfo: errCode:%d, lobbyDomain:%s, lobbyPort:%d\n");
  puVar2 = PTR_s_instance_100f7da58;
  uVar4 = (ulong)uVar3;
  uVar3 = (uint)param_2;
  if (*(int *)(this + 0x117a4) == 0) {
    if (uVar3 == 0) {
      pCVar7 = this + 0x38;
      if ((char)this[0x4f] < '\0') {
        pCVar7 = *(CGameSession **)pCVar7;
      }
      pCVar9 = this + 0x116f0;
      if ((char)this[0x11707] < '\0') {
        pCVar9 = *(CGameSession **)pCVar9;
      }
      if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
        CClientSession::InitSession
                  ((char *)this,(uint)pCVar7,(char *)(ulong)*(uint *)(this + 0x50),(char *)pCVar9);
        return;
      }
      goto LAB_10003d3b0;
    }
  }
  else {
    uVar4 = *(ulong *)(psVar8 + 8);
    if (-1 < (char)psVar8[0x17]) {
      uVar4 = (ulong)(byte)psVar8[0x17];
    }
    if (((int)param_4 == 0) || (uVar4 == 0)) {
      uVar1 = 9000;
      if (uVar3 != 0) {
        uVar1 = uVar3;
      }
      param_2 = (string *)(ulong)uVar1;
    }
    else if (uVar3 == 0) {
      ReCreateLobbySession(this,false);
      uVar4 = LobbySession::SetLobbyAddress
                        (*(LobbySession **)(this + 0x11780),psVar8,(ushort)param_4);
      if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
        SendGetTunnelList(this);
        return;
      }
      goto LAB_10003d3b0;
    }
  }
  WebSession::GetWebDomain();
  uVar5 = WebSession::GetWebPort(*(WebSession **)puVar2);
  WebLog(this,1,param_2,&local_250,uVar5);
  if (uStack_240._7_1_ < '\0') {
    operator_delete(local_250);
  }
  _printf("CGameSession::HandleLobbyInfo: errcode:%d\n");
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
  uStack_c8 = 0;
  local_d0 = 0;
  uStack_b8 = 0;
  uStack_c0 = 0;
  uStack_e8 = 0;
  local_f0 = 0;
  uStack_d8 = 0;
  uStack_e0 = 0;
  uStack_108 = 0;
  local_110 = 0;
  uStack_f8 = 0;
  uStack_100 = 0;
  uStack_128 = 0;
  local_130 = 0;
  uStack_118 = 0;
  uStack_120 = 0;
  uStack_148 = 0;
  local_150 = 0;
  uStack_138 = 0;
  uStack_140 = 0;
  uStack_168 = 0;
  local_170 = 0;
  uStack_158 = 0;
  uStack_160 = 0;
  uStack_188 = 0;
  local_190 = 0;
  uStack_178 = 0;
  uStack_180 = 0;
  uStack_1a8 = 0;
  local_1b0 = 0;
  uStack_198 = 0;
  uStack_1a0 = 0;
  uStack_1c8 = 0;
  local_1d0 = 0;
  uStack_1b8 = 0;
  uStack_1c0 = 0;
  uStack_1e8 = 0;
  local_1f0 = 0;
  uStack_1d8 = 0;
  uStack_1e0 = 0;
  uStack_208 = 0;
  local_210 = 0;
  uStack_1f8 = 0;
  uStack_200 = 0;
  uStack_228 = 0;
  local_230 = 0;
  uStack_218 = 0;
  uStack_220 = 0;
  uStack_248 = 0;
  local_250 = (void *)0x0;
  uStack_238 = 0;
  uStack_240 = 0;
  pcVar6 = (char *)CStringManager::GetString(0x208b);
  _snprintf((char *)&local_250,0x1ff,pcVar6);
  Game::SetWarning(*(Game **)PTR_s_instance_100f7db88,(char *)&local_250,true,true,0,false);
  uVar4 = BackToCharacterList(this);
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
LAB_10003d3b0:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail(uVar4);
}



