// refs to 0x100cbd746:
//   from 1007d2df8  in HandleGetServerList @ 1007d2cd8
//   from 1007d2e14  in HandleGetServerList @ 1007d2cd8
//   from 1007d2e98  in HandleGetServerList @ 1007d2cd8
// refs to 0x100cbd767:
//   from 1007d3444  in HandleGetUserCharactor @ 1007d3218
//   from 1007d345c  in HandleGetUserCharactor @ 1007d3218
//   from 1007d5128  in HandleGetConsumedInfo @ 1007d4e98
//   from 1007d5140  in HandleGetConsumedInfo @ 1007d4e98
// refs to 0x100cbd751:
//   from 1007d2eb8  in HandleGetServerList @ 1007d2cd8
//   from 1007d2ecc  in HandleGetServerList @ 1007d2cd8
// refs to 0x100cbd778:
//   from 1007d3528  in HandleGetUserCharactor @ 1007d3218
//   from 1007d353c  in HandleGetUserCharactor @ 1007d3218
//   from 1007d5214  in HandleGetConsumedInfo @ 1007d4e98
//   from 1007d5228  in HandleGetConsumedInfo @ 1007d4e98
// refs to 0x100cbd785:
//   from 1007d35b8  in HandleGetUserCharactor @ 1007d3218
//   from 1007d35cc  in HandleGetUserCharactor @ 1007d3218
//   from 1007d52a4  in HandleGetConsumedInfo @ 1007d4e98
//   from 1007d52b8  in HandleGetConsumedInfo @ 1007d4e98

// ==== HandleGetServerList @ 1007d2cd8 ====

/* WARNING: Removing unreachable block (ram,0x0001007d30d4) */
/* WARNING: Removing unreachable block (ram,0x0001007d30e8) */
/* XPlayerLib::GLXWebComponent::HandleGetServerList() */

void __thiscall XPlayerLib::GLXWebComponent::HandleGetServerList(GLXWebComponent *this)

{
  undefined8 *puVar1;
  uint uVar2;
  ulong uVar3;
  Value *pVVar4;
  long lVar5;
  undefined8 *puVar6;
  uint uVar8;
  Value aVStack_258 [24];
  undefined8 ***local_240;
  void **ppvStack_238;
  void **local_230;
  undefined8 ***pppuStack_228;
  void **ppvStack_220;
  void **local_218;
  Value aVStack_208 [24];
  void *local_1f0;
  undefined8 *local_1e8;
  undefined8 *local_1e0;
  undefined8 local_1d0;
  undefined8 local_1c8;
  undefined1 auStack_1c0 [48];
  void *local_190;
  char local_179;
  void *local_150;
  char local_139;
  undefined **local_130 [3];
  void *local_118;
  char local_101;
  void *local_f8 [2];
  char local_e1;
  void *local_e0 [2];
  char local_c9;
  void *local_c0;
  void *local_b8;
  void *local_b0;
  void **local_a8;
  undefined8 ***pppuStack_a0;
  void **local_98;
  undefined8 ***local_90;
  void **ppvStack_88;
  void **local_80;
  void *local_78 [3];
  undefined8 *puVar7;
  
  FUN_10008058c(local_130,0,6);
  local_130[0] = &PTR_thunk_FUN_1007dcab4_100eec400;
  local_c0 = (void *)0x0;
  local_b8 = (void *)0x0;
  local_b0 = (void *)0x0;
  Json::Reader::Reader((Reader *)&local_1f0);
  Json::Value::Value(aVStack_208,0);
  uVar3 = Json::Reader::parse((Reader *)&local_1f0,(string *)(this + 0x98),aVStack_208,true);
  if ((uVar3 & 1) != 0) {
    pVVar4 = (Value *)Json::Value::operator[](aVStack_208,"status");
    uVar3 = Json::Value::isNull(pVVar4);
    if ((uVar3 & 1) == 0) {
      Json::Value::operator[](aVStack_208,"status");
      Json::Value::asString();
      std::string::operator=((string *)local_f8,(string *)&local_240);
      if ((long)local_230 < 0) {
        operator_delete(local_240);
      }
    }
    pVVar4 = (Value *)Json::Value::operator[](aVStack_208,"msg");
    uVar3 = Json::Value::isNull(pVVar4);
    if ((uVar3 & 1) == 0) {
      Json::Value::operator[](aVStack_208,"msg");
      Json::Value::asString();
      std::string::operator=((string *)local_e0,(string *)&local_240);
      if ((long)local_230 < 0) {
        operator_delete(local_240);
      }
    }
    pVVar4 = (Value *)Json::Value::operator[](aVStack_208,"serverlist");
    uVar3 = Json::Value::isNull(pVVar4);
    if ((uVar3 & 1) == 0) {
      pVVar4 = (Value *)Json::Value::operator[](aVStack_208,"serverlist");
      uVar2 = Json::Value::size(pVVar4);
      if (uVar2 != 0) {
        uVar8 = 0;
        do {
          pppuStack_228 = (undefined8 ****)0x0;
          local_230 = (void **)0x0;
          local_218 = (void **)0x0;
          ppvStack_220 = (void **)0x0;
          ppvStack_238 = (void **)0x0;
          local_240 = (undefined8 ****)0x0;
          std::string::assign((char *)&local_240);
          std::string::assign((char *)&pppuStack_228);
          pVVar4 = (Value *)Json::Value::operator[](aVStack_208,"serverlist");
          pVVar4 = (Value *)Json::Value::operator[](pVVar4,uVar8);
          Json::Value::Value(aVStack_258,pVVar4);
          pVVar4 = (Value *)Json::Value::operator[](aVStack_258,"datacenter");
          uVar3 = Json::Value::isNull(pVVar4);
          if ((uVar3 & 1) == 0) {
            Json::Value::operator[](aVStack_258,"datacenter");
            Json::Value::asString();
            if ((long)local_230 < 0) {
              operator_delete(local_240);
            }
            ppvStack_238 = ppvStack_88;
            local_240 = local_90;
            local_230 = local_80;
          }
          pVVar4 = (Value *)Json::Value::operator[](aVStack_258,"name");
          uVar3 = Json::Value::isNull(pVVar4);
          if ((uVar3 & 1) == 0) {
            Json::Value::operator[](aVStack_258,"name");
            Json::Value::asString();
            if ((long)local_218 < 0) {
              operator_delete(pppuStack_228);
            }
            ppvStack_220 = ppvStack_88;
            pppuStack_228 = local_90;
            local_218 = local_80;
          }
          local_78[0] = local_b8;
          local_a8 = local_78;
          pppuStack_a0 = &local_240;
          local_98 = &local_c0;
          local_90 = &local_240;
          ppvStack_88 = &local_c0;
          local_80 = local_78;
          FUN_100046200(local_b8 < local_b0,&local_90,&local_a8);
          local_b8 = local_78[0];
          Json::Value::~Value(aVStack_258);
          if ((long)local_218 < 0) {
            operator_delete(pppuStack_228);
          }
          if ((long)local_230 < 0) {
            operator_delete(local_240);
          }
          uVar8 = uVar8 + 1;
        } while (uVar2 != uVar8);
      }
    }
    FUN_100792bd8(this,local_130);
  }
  Json::Value::~Value(aVStack_208);
  if (local_139 < '\0') {
    operator_delete(local_150);
  }
  if (local_179 < '\0') {
    operator_delete(local_190);
  }
  FUN_100080404(auStack_1c0);
  local_1c8 = 0;
  lVar5 = (long)local_1e0 - (long)local_1e8;
  puVar1 = local_1e0;
  while (uVar3 = lVar5 >> 3, local_1e0 = puVar1, 2 < uVar3) {
    operator_delete((void *)*local_1e8);
    local_1e8 = local_1e8 + 1;
    puVar1 = local_1e0;
    lVar5 = (long)local_1e0 - (long)local_1e8;
  }
  if (uVar3 == 1) {
    local_1d0 = 0x100;
  }
  else if (uVar3 == 2) {
    local_1d0 = 0x200;
  }
  puVar6 = local_1e8;
  if (local_1e8 != puVar1) {
    do {
      puVar7 = puVar6 + 1;
      operator_delete((void *)*puVar6);
      puVar6 = puVar7;
    } while (puVar7 != puVar1);
    if ((long)local_1e8 - (long)local_1e0 != 0) {
      local_1e0 = (undefined8 *)
                  ((long)local_1e0 + (((long)local_1e8 - (long)local_1e0) + 7U & 0xfffffffffffffff8)
                  );
    }
  }
  if (local_1f0 != (void *)0x0) {
    operator_delete(local_1f0);
  }
  local_130[0] = &PTR_thunk_FUN_1007dcab4_100eec400;
  if (local_c0 != (void *)0x0) {
    for (; local_c0 != local_b8; local_b8 = (void *)((long)local_b8 + -0x30)) {
    }
    local_b8 = local_c0;
    operator_delete(local_c0);
  }
  local_130[0] = &PTR_FUN_100e714e0;
  if (local_c9 < '\0') {
    operator_delete(local_e0[0]);
  }
  if (local_e1 < '\0') {
    operator_delete(local_f8[0]);
  }
  local_130[0] = &PTR_FUN_100e71030;
  if (local_101 < '\0') {
    operator_delete(local_118);
  }
  return;
}



// ==== HandleGetUserCharactor @ 1007d3218 ====

/* WARNING: Removing unreachable block (ram,0x0001007d3918) */
/* WARNING: Removing unreachable block (ram,0x0001007d3908) */
/* WARNING: Removing unreachable block (ram,0x0001007d38e0) */
/* XPlayerLib::GLXWebComponent::HandleGetUserCharactor() */

void __thiscall XPlayerLib::GLXWebComponent::HandleGetUserCharactor(GLXWebComponent *this)

{
  undefined8 *puVar1;
  void *pvVar2;
  char *pcVar3;
  void *pvVar4;
  uint uVar5;
  ulong uVar6;
  Value *pVVar7;
  long lVar8;
  undefined8 *puVar9;
  uint uVar11;
  char *local_288;
  long lStack_280;
  byte bStack_271;
  Value aVStack_270 [24];
  int local_258;
  undefined4 uStack_254;
  char *local_250;
  long lStack_248;
  undefined8 local_240;
  char *local_238;
  long lStack_230;
  undefined8 local_228;
  char *local_220;
  long lStack_218;
  undefined8 local_210;
  char *local_208;
  long lStack_200;
  undefined8 local_1f8;
  char *local_1f0;
  long lStack_1e8;
  undefined8 local_1e0;
  int local_1d8;
  int local_1d0;
  int local_1cc;
  Value aVStack_1c8 [24];
  void *local_1b0;
  undefined8 *local_1a8;
  undefined8 *local_1a0;
  undefined8 local_190;
  undefined8 local_188;
  undefined1 auStack_180 [48];
  void *local_150;
  char local_139;
  void *local_110;
  char local_f9;
  undefined **local_f0 [7];
  string local_b8 [24];
  string local_a0 [32];
  void *local_80;
  void *local_78;
  void *local_70 [2];
  undefined8 *puVar10;
  
  FUN_10008058c(local_f0,0,7);
  local_f0[0] = &PTR_FUN_100eec438;
  local_80 = (void *)0x0;
  local_78 = (void *)0x0;
  local_70[0] = (void *)0x0;
  Json::Reader::Reader((Reader *)&local_1b0);
  Json::Value::Value(aVStack_1c8,0);
  uVar6 = Json::Reader::parse((Reader *)&local_1b0,(string *)(this + 0x98),aVStack_1c8,true);
  if ((uVar6 & 1) != 0) {
    pVVar7 = (Value *)Json::Value::operator[](aVStack_1c8,"status");
    uVar6 = Json::Value::isNull(pVVar7);
    if ((uVar6 & 1) == 0) {
      Json::Value::operator[](aVStack_1c8,"status");
      Json::Value::asString();
      std::string::operator=(local_b8,(string *)&local_258);
      if (lStack_248 < 0) {
        operator_delete((void *)CONCAT44(uStack_254,local_258));
      }
    }
    pVVar7 = (Value *)Json::Value::operator[](aVStack_1c8,"msg");
    uVar6 = Json::Value::isNull(pVVar7);
    if ((uVar6 & 1) == 0) {
      Json::Value::operator[](aVStack_1c8,"msg");
      Json::Value::asString();
      std::string::operator=(local_a0,(string *)&local_258);
      if (lStack_248 < 0) {
        operator_delete((void *)CONCAT44(uStack_254,local_258));
      }
    }
    pVVar7 = (Value *)Json::Value::operator[](aVStack_1c8,"characters");
    uVar6 = Json::Value::isNull(pVVar7);
    if ((uVar6 & 1) == 0) {
      pVVar7 = (Value *)Json::Value::operator[](aVStack_1c8,"characters");
      uVar5 = Json::Value::size(pVVar7);
      if (uVar5 != 0) {
        uVar11 = 0;
        do {
          FUN_1007dcc74(&local_258);
          pVVar7 = (Value *)Json::Value::operator[](aVStack_1c8,"characters");
          pVVar7 = (Value *)Json::Value::operator[](pVVar7,uVar11);
          Json::Value::Value(aVStack_270,pVVar7);
          pVVar7 = (Value *)Json::Value::operator[](aVStack_270,"id");
          uVar6 = Json::Value::isNull(pVVar7);
          if ((uVar6 & 1) == 0) {
            Json::Value::operator[](aVStack_270,"id");
            Json::Value::asString();
            pcVar3 = local_288;
            if ((char)bStack_271 < '\0') {
              local_258 = _atoi(local_288);
              operator_delete(pcVar3);
            }
            else {
              local_258 = _atoi((char *)&local_288);
            }
          }
          pVVar7 = (Value *)Json::Value::operator[](aVStack_270,"vserver");
          uVar6 = Json::Value::isNull(pVVar7);
          if ((uVar6 & 1) == 0) {
            Json::Value::operator[](aVStack_270,"vserver");
            Json::Value::asString();
            if (local_1f8._7_1_ < '\0') {
              operator_delete(local_208);
            }
            lStack_200 = lStack_280;
            local_208 = local_288;
            local_1f8 = (ulong)bStack_271 << 0x38;
          }
          pVVar7 = (Value *)Json::Value::operator[](aVStack_270,"time");
          uVar6 = Json::Value::isNull(pVVar7);
          if ((uVar6 & 1) == 0) {
            Json::Value::operator[](aVStack_270,"time");
            Json::Value::asString();
            if (local_210._7_1_ < '\0') {
              operator_delete(local_220);
            }
            lStack_218 = lStack_280;
            local_220 = local_288;
            local_210 = (ulong)bStack_271 << 0x38;
          }
          pVVar7 = (Value *)Json::Value::operator[](aVStack_270,"creation");
          uVar6 = Json::Value::isNull(pVVar7);
          if ((uVar6 & 1) == 0) {
            Json::Value::operator[](aVStack_270,"creation");
            Json::Value::asString();
            if (local_240._7_1_ < '\0') {
              operator_delete(local_250);
            }
            lStack_248 = lStack_280;
            local_250 = local_288;
            local_240 = (ulong)bStack_271 << 0x38;
          }
          pVVar7 = (Value *)Json::Value::operator[](aVStack_270,"cname");
          uVar6 = Json::Value::isNull(pVVar7);
          if ((uVar6 & 1) == 0) {
            Json::Value::operator[](aVStack_270,"cname");
            Json::Value::asString();
            if (local_228._7_1_ < '\0') {
              operator_delete(local_238);
            }
            lStack_230 = lStack_280;
            local_238 = local_288;
            local_228 = (ulong)bStack_271 << 0x38;
          }
          pVVar7 = (Value *)Json::Value::operator[](aVStack_270,"vsname");
          uVar6 = Json::Value::isNull(pVVar7);
          if ((uVar6 & 1) == 0) {
            Json::Value::operator[](aVStack_270,"vsname");
            Json::Value::asString();
            if (local_1e0._7_1_ < '\0') {
              operator_delete(local_1f0);
            }
            lStack_1e8 = lStack_280;
            local_1f0 = local_288;
            local_1e0 = (ulong)bStack_271 << 0x38;
          }
          pVVar7 = (Value *)Json::Value::operator[](aVStack_270,"vstatus");
          uVar6 = Json::Value::isNull(pVVar7);
          if ((uVar6 & 1) == 0) {
            Json::Value::operator[](aVStack_270,"vstatus");
            Json::Value::asString();
            pcVar3 = local_288;
            if ((char)bStack_271 < '\0') {
              local_1d8 = _atoi(local_288);
              operator_delete(pcVar3);
            }
            else {
              local_1d8 = _atoi((char *)&local_288);
            }
          }
          pVVar7 = (Value *)Json::Value::operator[](aVStack_270,"creation_room");
          uVar6 = Json::Value::isNull(pVVar7);
          if ((uVar6 & 1) == 0) {
            Json::Value::operator[](aVStack_270,"creation_room");
            Json::Value::asString();
            pcVar3 = local_288;
            if ((char)bStack_271 < '\0') {
              local_1d0 = _atoi(local_288);
              operator_delete(pcVar3);
            }
            else {
              local_1d0 = _atoi((char *)&local_288);
            }
          }
          pVVar7 = (Value *)Json::Value::operator[](aVStack_270,"last_login_room");
          uVar6 = Json::Value::isNull(pVVar7);
          if ((uVar6 & 1) == 0) {
            Json::Value::operator[](aVStack_270,"last_login_room");
            Json::Value::asString();
            pcVar3 = local_288;
            if ((char)bStack_271 < '\0') {
              local_1cc = _atoi(local_288);
              operator_delete(pcVar3);
            }
            else {
              local_1cc = _atoi((char *)&local_288);
            }
          }
          pvVar2 = local_78;
          if (local_78 < local_70[0]) {
            FUN_100046558(local_78,&local_258);
            local_78 = (void *)((long)pvVar2 + 0x90);
          }
          else {
            local_78 = (void *)FUN_100046700(&local_80,&local_258);
          }
          Json::Value::~Value(aVStack_270);
          if (local_1e0 < 0) {
            operator_delete(local_1f0);
          }
          if (local_1f8 < 0) {
            operator_delete(local_208);
          }
          if (local_210 < 0) {
            operator_delete(local_220);
          }
          if (local_228 < 0) {
            operator_delete(local_238);
          }
          if (local_240 < 0) {
            operator_delete(local_250);
          }
          uVar11 = uVar11 + 1;
        } while (uVar5 != uVar11);
      }
    }
    FUN_100792bd8(this,local_f0);
  }
  Json::Value::~Value(aVStack_1c8);
  if (local_f9 < '\0') {
    operator_delete(local_110);
  }
  if (local_139 < '\0') {
    operator_delete(local_150);
  }
  FUN_100080404(auStack_180);
  local_188 = 0;
  lVar8 = (long)local_1a0 - (long)local_1a8;
  puVar1 = local_1a0;
  while (uVar6 = lVar8 >> 3, local_1a0 = puVar1, 2 < uVar6) {
    operator_delete((void *)*local_1a8);
    local_1a8 = local_1a8 + 1;
    puVar1 = local_1a0;
    lVar8 = (long)local_1a0 - (long)local_1a8;
  }
  if (uVar6 == 1) {
    local_190 = 0x100;
  }
  else if (uVar6 == 2) {
    local_190 = 0x200;
  }
  puVar9 = local_1a8;
  if (local_1a8 != puVar1) {
    do {
      puVar10 = puVar9 + 1;
      operator_delete((void *)*puVar9);
      puVar9 = puVar10;
    } while (puVar10 != puVar1);
    if ((long)local_1a8 - (long)local_1a0 != 0) {
      local_1a0 = (undefined8 *)
                  ((long)local_1a0 + (((long)local_1a8 - (long)local_1a0) + 7U & 0xfffffffffffffff8)
                  );
    }
  }
  if (local_1b0 != (void *)0x0) {
    operator_delete(local_1b0);
  }
  pvVar4 = local_80;
  local_f0[0] = &PTR_FUN_100eec438;
  pvVar2 = local_78;
  if (local_80 != (void *)0x0) {
    while (pvVar4 != pvVar2) {
      FUN_100045bec(local_70,(void *)((long)pvVar2 + -0x90));
      pvVar2 = (void *)((long)pvVar2 + -0x90);
    }
    local_78 = pvVar4;
    operator_delete(local_80);
  }
  return;
}



// ==== HandleGetConsumedInfo @ 1007d4e98 ====

/* WARNING: Type propagation algorithm not settling */
/* XPlayerLib::GLXWebComponent::HandleGetConsumedInfo() */

void __thiscall XPlayerLib::GLXWebComponent::HandleGetConsumedInfo(GLXWebComponent *this)

{
  undefined8 *puVar1;
  long *****ppppplVar2;
  long *******ppppppplVar3;
  int iVar4;
  uint uVar5;
  ulong uVar6;
  Value *pVVar7;
  long lVar8;
  long *******ppppppplVar9;
  undefined8 *puVar10;
  uint uVar12;
  undefined8 local_320;
  undefined8 uStack_318;
  byte bStack_309;
  Value aVStack_308 [24];
  long *******local_2f0;
  long *****local_2e8;
  undefined8 uStack_2e0;
  undefined8 local_2d8;
  long *****local_2d0;
  long *****ppppplStack_2c8;
  undefined8 local_2c0;
  long *****local_2b8;
  long *****ppppplStack_2b0;
  undefined8 local_2a8;
  long *****local_2a0;
  long *****ppppplStack_298;
  undefined8 local_290;
  long *****local_288;
  long *****ppppplStack_280;
  undefined8 local_278;
  int local_270;
  int local_26c;
  int local_268;
  int local_264;
  Value aVStack_260 [24];
  void *local_248;
  undefined8 *local_240;
  undefined8 *local_238;
  undefined8 local_228;
  undefined8 local_220;
  undefined1 auStack_218 [48];
  void *local_1e8;
  char local_1d1;
  void *local_1a8;
  char local_191;
  undefined1 auStack_188 [56];
  string asStack_150 [24];
  string asStack_138 [32];
  undefined1 auStack_118 [8];
  ulong local_110;
  ulong local_108;
  long ****pppplStack_100;
  long ******local_f8;
  long ******local_f0;
  int local_e8;
  string asStack_e0 [24];
  string asStack_c8 [24];
  string asStack_b0 [24];
  string asStack_98 [24];
  int local_80;
  int local_7c;
  double local_78;
  long ******local_70 [2];
  undefined8 *puVar11;
  
  FUN_1007dd278(auStack_188,0);
  Json::Reader::Reader((Reader *)&local_248);
  Json::Value::Value(aVStack_260,0);
  uVar6 = Json::Reader::parse((Reader *)&local_248,(string *)(this + 0x98),aVStack_260,true);
  if ((uVar6 & 1) != 0) {
    pVVar7 = (Value *)Json::Value::operator[](aVStack_260,"status");
    uVar6 = Json::Value::isNull(pVVar7);
    if ((uVar6 & 1) == 0) {
      Json::Value::operator[](aVStack_260,"status");
      Json::Value::asString();
      std::string::operator=(asStack_150,(string *)&local_2f0);
      if ((long)uStack_2e0 < 0) {
        operator_delete(local_2f0);
      }
    }
    pVVar7 = (Value *)Json::Value::operator[](aVStack_260,"msg");
    uVar6 = Json::Value::isNull(pVVar7);
    if ((uVar6 & 1) == 0) {
      Json::Value::operator[](aVStack_260,"msg");
      Json::Value::asString();
      std::string::operator=(asStack_138,(string *)&local_2f0);
      if ((long)uStack_2e0 < 0) {
        operator_delete(local_2f0);
      }
    }
    pVVar7 = (Value *)Json::Value::operator[](aVStack_260,"character_slot_count");
    uVar6 = Json::Value::isNull(pVVar7);
    if ((uVar6 & 1) == 0) {
      Json::Value::operator[](aVStack_260,"character_slot_count");
      Json::Value::asString();
      ppppplVar2 = uStack_2e0;
      ppppppplVar3 = local_2f0;
      ppppppplVar9 = local_2f0;
      if (-1 < (long)uStack_2e0) {
        ppppppplVar9 = (long *******)&local_2f0;
      }
      local_e8 = _atoi((char *)ppppppplVar9);
      if ((long)ppppplVar2 < 0) {
        operator_delete(ppppppplVar3);
      }
    }
    pVVar7 = (Value *)Json::Value::operator[](aVStack_260,"characters");
    uVar6 = Json::Value::isNull(pVVar7);
    if ((uVar6 & 1) == 0) {
      pVVar7 = (Value *)Json::Value::operator[](aVStack_260,"characters");
      iVar4 = Json::Value::isArray(pVVar7);
      if (iVar4 != 0) {
        pVVar7 = (Value *)Json::Value::operator[](aVStack_260,"characters");
        uVar5 = Json::Value::size(pVVar7);
        if (uVar5 != 0) {
          uVar12 = 0;
          do {
            FUN_1007dcc74(&local_2f0);
            pVVar7 = (Value *)Json::Value::operator[](aVStack_260,"characters");
            pVVar7 = (Value *)Json::Value::operator[](pVVar7,uVar12);
            Json::Value::Value(aVStack_308,pVVar7);
            pVVar7 = (Value *)Json::Value::operator[](aVStack_308,"id");
            uVar6 = Json::Value::isNull(pVVar7);
            if ((uVar6 & 1) == 0) {
              Json::Value::operator[](aVStack_308,"id");
              Json::Value::asString();
              ppppplVar2 = local_320;
              if ((char)bStack_309 < '\0') {
                iVar4 = _atoi((char *)local_320);
                local_2f0 = (long *******)CONCAT44(local_2f0._4_4_,iVar4);
                operator_delete(ppppplVar2);
              }
              else {
                iVar4 = _atoi((char *)&local_320);
                local_2f0 = (long *******)CONCAT44(local_2f0._4_4_,iVar4);
              }
            }
            pVVar7 = (Value *)Json::Value::operator[](aVStack_308,"vserver");
            uVar6 = Json::Value::isNull(pVVar7);
            if ((uVar6 & 1) == 0) {
              Json::Value::operator[](aVStack_308,"vserver");
              Json::Value::asString();
              if (local_290._7_1_ < '\0') {
                operator_delete(local_2a0);
              }
              ppppplStack_298 = uStack_318;
              local_2a0 = local_320;
              local_290 = (ulong)bStack_309 << 0x38;
            }
            pVVar7 = (Value *)Json::Value::operator[](aVStack_308,"time");
            uVar6 = Json::Value::isNull(pVVar7);
            if ((uVar6 & 1) == 0) {
              Json::Value::operator[](aVStack_308,"time");
              Json::Value::asString();
              if (local_2a8._7_1_ < '\0') {
                operator_delete(local_2b8);
              }
              ppppplStack_2b0 = uStack_318;
              local_2b8 = local_320;
              local_2a8 = (ulong)bStack_309 << 0x38;
            }
            pVVar7 = (Value *)Json::Value::operator[](aVStack_308,"creation");
            uVar6 = Json::Value::isNull(pVVar7);
            if ((uVar6 & 1) == 0) {
              Json::Value::operator[](aVStack_308,"creation");
              Json::Value::asString();
              if (local_2d8._7_1_ < '\0') {
                operator_delete(local_2e8);
              }
              uStack_2e0 = uStack_318;
              local_2e8 = local_320;
              local_2d8 = (ulong)bStack_309 << 0x38;
            }
            pVVar7 = (Value *)Json::Value::operator[](aVStack_308,"cname");
            uVar6 = Json::Value::isNull(pVVar7);
            if ((uVar6 & 1) == 0) {
              Json::Value::operator[](aVStack_308,"cname");
              Json::Value::asString();
              if (local_2c0._7_1_ < '\0') {
                operator_delete(local_2d0);
              }
              ppppplStack_2c8 = uStack_318;
              local_2d0 = local_320;
              local_2c0 = (ulong)bStack_309 << 0x38;
            }
            pVVar7 = (Value *)Json::Value::operator[](aVStack_308,"vsname");
            uVar6 = Json::Value::isNull(pVVar7);
            if ((uVar6 & 1) == 0) {
              Json::Value::operator[](aVStack_308,"vsname");
              Json::Value::asString();
              if (local_278._7_1_ < '\0') {
                operator_delete(local_288);
              }
              ppppplStack_280 = uStack_318;
              local_288 = local_320;
              local_278 = (ulong)bStack_309 << 0x38;
            }
            pVVar7 = (Value *)Json::Value::operator[](aVStack_308,"vstatus");
            uVar6 = Json::Value::isNull(pVVar7);
            if ((uVar6 & 1) == 0) {
              Json::Value::operator[](aVStack_308,"vstatus");
              Json::Value::asString();
              ppppplVar2 = local_320;
              if ((char)bStack_309 < '\0') {
                local_270 = _atoi((char *)local_320);
                operator_delete(ppppplVar2);
              }
              else {
                local_270 = _atoi((char *)&local_320);
              }
            }
            pVVar7 = (Value *)Json::Value::operator[](aVStack_308,"gold_amount");
            uVar6 = Json::Value::isNull(pVVar7);
            if ((uVar6 & 1) == 0) {
              Json::Value::operator[](aVStack_308,"gold_amount");
              Json::Value::asString();
              ppppplVar2 = local_320;
              if ((char)bStack_309 < '\0') {
                local_26c = _atoi((char *)local_320);
                operator_delete(ppppplVar2);
              }
              else {
                local_26c = _atoi((char *)&local_320);
              }
            }
            pVVar7 = (Value *)Json::Value::operator[](aVStack_308,"creation_room");
            uVar6 = Json::Value::isNull(pVVar7);
            if ((uVar6 & 1) == 0) {
              Json::Value::operator[](aVStack_308,"creation_room");
              Json::Value::asString();
              ppppplVar2 = local_320;
              if ((char)bStack_309 < '\0') {
                local_268 = _atoi((char *)local_320);
                operator_delete(ppppplVar2);
              }
              else {
                local_268 = _atoi((char *)&local_320);
              }
            }
            pVVar7 = (Value *)Json::Value::operator[](aVStack_308,"last_login_room");
            uVar6 = Json::Value::isNull(pVVar7);
            if ((uVar6 & 1) == 0) {
              Json::Value::operator[](aVStack_308,"last_login_room");
              Json::Value::asString();
              ppppplVar2 = local_320;
              if ((char)bStack_309 < '\0') {
                local_264 = _atoi((char *)local_320);
                operator_delete(ppppplVar2);
              }
              else {
                local_264 = _atoi((char *)&local_320);
              }
            }
            uVar6 = local_110;
            if (local_110 < local_108) {
              FUN_100046558(local_110,&local_2f0);
              local_110 = uVar6 + 0x90;
            }
            else {
              local_110 = FUN_100046700(auStack_118,&local_2f0);
            }
            Json::Value::~Value(aVStack_308);
            if (local_278 < 0) {
              operator_delete(local_288);
            }
            if (local_290 < 0) {
              operator_delete(local_2a0);
            }
            if (local_2a8 < 0) {
              operator_delete(local_2b8);
            }
            if (local_2c0 < 0) {
              operator_delete(local_2d0);
            }
            if (local_2d8 < 0) {
              operator_delete(local_2e8);
            }
            uVar12 = uVar12 + 1;
          } while (uVar5 != uVar12);
        }
      }
    }
    pVVar7 = (Value *)Json::Value::operator[](aVStack_260,"slots");
    uVar6 = Json::Value::isNull(pVVar7);
    if ((uVar6 & 1) == 0) {
      pVVar7 = (Value *)Json::Value::operator[](aVStack_260,"slots");
      iVar4 = Json::Value::isArray(pVVar7);
      if (iVar4 != 0) {
        pVVar7 = (Value *)Json::Value::operator[](aVStack_260,"slots");
        uVar5 = Json::Value::size(pVVar7);
        if (uVar5 != 0) {
          uVar12 = 0;
          do {
            uStack_318 = (long *****)0xffffffff00000000;
            local_320 = (long *****)0xffffffff00000000;
            pVVar7 = (Value *)Json::Value::operator[](aVStack_260,"slots");
            pVVar7 = (Value *)Json::Value::operator[](pVVar7,uVar12);
            Json::Value::Value(aVStack_308,pVVar7);
            pVVar7 = (Value *)Json::Value::operator[](aVStack_308,"id");
            uVar6 = Json::Value::isNull(pVVar7);
            if ((uVar6 & 1) == 0) {
              Json::Value::operator[](aVStack_308,"id");
              Json::Value::asString();
              ppppppplVar9 = local_2f0;
              if ((long)uStack_2e0 < 0) {
                iVar4 = _atoi((char *)local_2f0);
                local_320 = (long *****)CONCAT44(local_320._4_4_,iVar4);
                operator_delete(ppppppplVar9);
              }
              else {
                iVar4 = _atoi((char *)&local_2f0);
                local_320 = (long *****)CONCAT44(local_320._4_4_,iVar4);
              }
            }
            pVVar7 = (Value *)Json::Value::operator[](aVStack_308,"available");
            uVar6 = Json::Value::isNull(pVVar7);
            if ((uVar6 & 1) == 0) {
              Json::Value::operator[](aVStack_308,"available");
              Json::Value::asString();
              ppppppplVar9 = local_2f0;
              if ((long)uStack_2e0 < 0) {
                iVar4 = _atoi((char *)local_2f0);
                local_320 = (long *****)CONCAT44(iVar4,(undefined4)local_320);
                operator_delete(ppppppplVar9);
              }
              else {
                iVar4 = _atoi((char *)&local_2f0);
                local_320 = (long *****)CONCAT44(iVar4,(undefined4)local_320);
              }
            }
            pVVar7 = (Value *)Json::Value::operator[](aVStack_308,"cost");
            uVar6 = Json::Value::isNull(pVVar7);
            if ((uVar6 & 1) == 0) {
              Json::Value::operator[](aVStack_308,"cost");
              Json::Value::asString();
              ppppppplVar9 = local_2f0;
              if ((long)uStack_2e0 < 0) {
                iVar4 = _atoi((char *)local_2f0);
                uStack_318 = (long *****)CONCAT44(uStack_318._4_4_,iVar4);
                operator_delete(ppppppplVar9);
              }
              else {
                iVar4 = _atoi((char *)&local_2f0);
                uStack_318 = (long *****)CONCAT44(uStack_318._4_4_,iVar4);
              }
            }
            pVVar7 = (Value *)Json::Value::operator[](aVStack_308,"credit");
            uVar6 = Json::Value::isNull(pVVar7);
            if ((uVar6 & 1) == 0) {
              Json::Value::operator[](aVStack_308,"credit");
              Json::Value::asString();
              if ((long)uStack_2e0 < 0) {
                if (local_2e8 == (long *****)0x4) {
                  ppppppplVar9 = local_2f0;
                  if (*(int *)local_2f0 == 0x646c6f67) goto LAB_1007d573c;
LAB_1007d56d4:
                  if (*(int *)ppppppplVar9 == 0x656e7572) {
                    uStack_318 = (long *****)CONCAT44(1,(undefined4)uStack_318);
                    goto joined_r0x0001007d5744;
                  }
                }
LAB_1007d56e8:
                uStack_318 = (long *****)CONCAT44(0xffffffff,(undefined4)uStack_318);
              }
              else {
                if (uStack_2e0._7_1_ != '\x04') goto LAB_1007d56e8;
                if ((int)local_2f0 != 0x646c6f67) {
                  ppppppplVar9 = (long *******)&local_2f0;
                  goto LAB_1007d56d4;
                }
LAB_1007d573c:
                uStack_318 = (long *****)((ulong)uStack_318 & 0xffffffff);
              }
joined_r0x0001007d5744:
              if ((long)uStack_2e0 < 0) {
                operator_delete(local_2f0);
              }
            }
            local_70[0] = local_f8;
            local_2f0 = local_70;
            local_2e8 = (long *****)&local_320;
            uStack_2e0 = &pppplStack_100;
            if (local_f8 < local_f0) {
              local_f8[1] = uStack_318;
              *local_f8 = local_320;
              local_f8 = local_f8 + 2;
            }
            else {
              FUN_10012d5f0(&local_2f0);
              local_f8 = local_70[0];
            }
            Json::Value::~Value(aVStack_308);
            uVar12 = uVar12 + 1;
          } while (uVar5 != uVar12);
        }
      }
    }
    pVVar7 = (Value *)Json::Value::operator[](aVStack_260,"rune");
    uVar6 = Json::Value::isNull(pVVar7);
    if ((uVar6 & 1) == 0) {
      Json::Value::operator[](aVStack_260,"rune");
      Json::Value::asString();
      std::string::operator=(asStack_e0,(string *)&local_2f0);
      if ((long)uStack_2e0 < 0) {
        operator_delete(local_2f0);
      }
    }
    pVVar7 = (Value *)Json::Value::operator[](aVStack_260,"gold");
    uVar6 = Json::Value::isNull(pVVar7);
    if ((uVar6 & 1) == 0) {
      Json::Value::operator[](aVStack_260,"gold");
      Json::Value::asString();
      std::string::operator=(asStack_c8,(string *)&local_2f0);
      if ((long)uStack_2e0 < 0) {
        operator_delete(local_2f0);
      }
    }
    pVVar7 = (Value *)Json::Value::operator[](aVStack_260,"sub_expired");
    uVar6 = Json::Value::isNull(pVVar7);
    if ((uVar6 & 1) == 0) {
      Json::Value::operator[](aVStack_260,"sub_expired");
      Json::Value::asString();
      std::string::operator=(asStack_b0,(string *)&local_2f0);
      if ((long)uStack_2e0 < 0) {
        operator_delete(local_2f0);
      }
    }
    pVVar7 = (Value *)Json::Value::operator[](aVStack_260,"time");
    uVar6 = Json::Value::isNull(pVVar7);
    if ((uVar6 & 1) == 0) {
      Json::Value::operator[](aVStack_260,"time");
      Json::Value::asString();
      std::string::operator=(asStack_98,(string *)&local_2f0);
      if ((long)uStack_2e0 < 0) {
        operator_delete(local_2f0);
      }
    }
    pVVar7 = (Value *)Json::Value::operator[](aVStack_260,"game_master_level");
    uVar6 = Json::Value::isNull(pVVar7);
    if ((uVar6 & 1) == 0) {
      Json::Value::operator[](aVStack_260,"game_master_level");
      Json::Value::asString();
      ppppppplVar9 = local_2f0;
      if ((long)uStack_2e0 < 0) {
        if ((local_2e8 == (long *****)0x0) ||
           ((local_2e8 == (long *****)0x2 && (*(short *)local_2f0 == 0x312d)))) {
          local_7c = -1;
        }
        else {
          local_7c = _atoi((char *)local_2f0);
        }
        operator_delete(ppppppplVar9);
      }
      else if ((uStack_2e0._7_1_ == '\0') ||
              ((uStack_2e0._7_1_ == '\x02' && ((short)local_2f0 == 0x312d)))) {
        local_7c = -1;
      }
      else {
        local_7c = _atoi((char *)&local_2f0);
      }
    }
    pVVar7 = (Value *)Json::Value::operator[](aVStack_260,"subscription_status");
    uVar6 = Json::Value::isNull(pVVar7);
    if ((uVar6 & 1) == 0) {
      Json::Value::operator[](aVStack_260,"subscription_status");
      Json::Value::asString();
      ppppppplVar9 = local_2f0;
      if ((long)uStack_2e0 < 0) {
        local_80 = _atoi((char *)local_2f0);
        operator_delete(ppppppplVar9);
      }
      else {
        local_80 = _atoi((char *)&local_2f0);
      }
    }
    pVVar7 = (Value *)Json::Value::operator[](aVStack_260,"rmb_to_runes_rate");
    uVar6 = Json::Value::isNull(pVVar7);
    if ((uVar6 & 1) == 0) {
      Json::Value::operator[](aVStack_260,"rmb_to_runes_rate");
      Json::Value::asString();
      ppppppplVar9 = local_2f0;
      if ((long)uStack_2e0 < 0) {
        local_78 = _atof((char *)local_2f0);
        operator_delete(ppppppplVar9);
      }
      else {
        local_78 = _atof((char *)&local_2f0);
      }
    }
    FUN_100792bd8(this,auStack_188);
  }
  Json::Value::~Value(aVStack_260);
  if (local_191 < '\0') {
    operator_delete(local_1a8);
  }
  if (local_1d1 < '\0') {
    operator_delete(local_1e8);
  }
  FUN_100080404(auStack_218);
  local_220 = 0;
  lVar8 = (long)local_238 - (long)local_240;
  puVar1 = local_238;
  while (uVar6 = lVar8 >> 3, local_238 = puVar1, 2 < uVar6) {
    operator_delete((void *)*local_240);
    local_240 = local_240 + 1;
    puVar1 = local_238;
    lVar8 = (long)local_238 - (long)local_240;
  }
  if (uVar6 == 1) {
    local_228 = 0x100;
  }
  else if (uVar6 == 2) {
    local_228 = 0x200;
  }
  puVar10 = local_240;
  if (local_240 != puVar1) {
    do {
      puVar11 = puVar10 + 1;
      operator_delete((void *)*puVar10);
      puVar10 = puVar11;
    } while (puVar11 != puVar1);
    if ((long)local_240 - (long)local_238 != 0) {
      local_238 = (undefined8 *)
                  ((long)local_238 + (((long)local_240 - (long)local_238) + 7U & 0xfffffffffffffff8)
                  );
    }
  }
  if (local_248 != (void *)0x0) {
    operator_delete(local_248);
  }
  FUN_1007dd3e4(auStack_188);
  return;
}



