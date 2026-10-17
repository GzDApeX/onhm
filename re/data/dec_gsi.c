// ==== HandleGetServerInfo @ 1007dac0c ====

/* WARNING: Removing unreachable block (ram,0x0001007daff4) */
/* WARNING: Removing unreachable block (ram,0x0001007dafe4) */
/* WARNING: Removing unreachable block (ram,0x0001007dafc0) */
/* XPlayerLib::GLXWebComponent::HandleGetServerInfo() */

void __thiscall XPlayerLib::GLXWebComponent::HandleGetServerInfo(GLXWebComponent *this)

{
  undefined8 *puVar1;
  int iVar2;
  uint uVar3;
  ulong uVar4;
  Value *pVVar5;
  long lVar6;
  undefined8 *puVar7;
  uint uVar9;
  void *local_230;
  undefined8 uStack_228;
  long local_220;
  void *local_218;
  undefined8 uStack_210;
  long local_208;
  void *local_200;
  undefined8 uStack_1f8;
  byte bStack_1e9;
  void *local_1e8;
  undefined8 uStack_1e0;
  byte bStack_1d1;
  Value aVStack_1d0 [24];
  Value aVStack_1b8 [24];
  undefined8 *local_1a0;
  undefined8 *local_198;
  undefined8 *local_190;
  undefined8 local_180;
  undefined8 local_178;
  undefined1 auStack_170 [48];
  void *local_140;
  char local_129;
  void *local_100;
  char local_e9;
  undefined **local_e0 [7];
  string local_a8 [24];
  string local_90 [32];
  undefined8 *local_70;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined8 **local_58;
  undefined8 *puVar8;
  
  FUN_10008058c(local_e0,0,0x22);
  local_68 = 0;
  uStack_60 = 0;
  local_e0[0] = &PTR_FUN_100eec9b0;
  local_70 = &local_68;
  Json::Reader::Reader((Reader *)&local_1a0);
  Json::Value::Value(aVStack_1b8,0);
  uVar4 = Json::Reader::parse((Reader *)&local_1a0,(string *)(this + 0x98),aVStack_1b8,true);
  if ((uVar4 & 1) != 0) {
    pVVar5 = (Value *)Json::Value::operator[](aVStack_1b8,"status");
    uVar4 = Json::Value::isNull(pVVar5);
    if ((uVar4 & 1) == 0) {
      Json::Value::operator[](aVStack_1b8,"status");
      Json::Value::asString();
      std::string::operator=(local_a8,(string *)&local_230);
      if (local_220 < 0) {
        operator_delete(local_230);
      }
    }
    pVVar5 = (Value *)Json::Value::operator[](aVStack_1b8,"msg");
    uVar4 = Json::Value::isNull(pVVar5);
    if ((uVar4 & 1) == 0) {
      Json::Value::operator[](aVStack_1b8,"msg");
      Json::Value::asString();
      std::string::operator=(local_90,(string *)&local_230);
      if (local_220 < 0) {
        operator_delete(local_230);
      }
    }
    pVVar5 = (Value *)Json::Value::operator[](aVStack_1b8,"list");
    uVar4 = Json::Value::isNull(pVVar5);
    if ((uVar4 & 1) == 0) {
      pVVar5 = (Value *)Json::Value::operator[](aVStack_1b8,"list");
      Json::Value::Value(aVStack_1d0,pVVar5);
      uVar4 = Json::Value::isArray(aVStack_1d0);
      if (((uVar4 & 1) != 0) || (iVar2 = Json::Value::isObject(aVStack_1d0), iVar2 != 0)) {
        for (uVar9 = 0; uVar3 = Json::Value::size(aVStack_1d0), uVar9 < uVar3; uVar9 = uVar9 + 1) {
          Json::Value::getKey((int)aVStack_1d0);
          Json::Value::operator[](aVStack_1d0,(string *)&local_1e8);
          Json::Value::asString();
          if ((char)bStack_1d1 < '\0') {
            FUN_10000f614(&local_230,local_1e8,uStack_1e0);
          }
          else {
            uStack_228 = uStack_1e0;
            local_230 = local_1e8;
            local_220 = (ulong)bStack_1d1 << 0x38;
          }
          if ((char)bStack_1e9 < '\0') {
            FUN_10000f614(&local_218,local_200,uStack_1f8);
          }
          else {
            uStack_210 = uStack_1f8;
            local_218 = local_200;
            local_208 = (ulong)bStack_1e9 << 0x38;
          }
          local_58 = &local_70;
          FUN_10070be54(&local_58,&local_230,&local_230);
          if (local_208 < 0) {
            operator_delete(local_218);
          }
          if (local_220 < 0) {
            operator_delete(local_230);
          }
          if ((char)bStack_1e9 < '\0') {
            operator_delete(local_200);
          }
          if ((char)bStack_1d1 < '\0') {
            operator_delete(local_1e8);
          }
        }
      }
      Json::Value::~Value(aVStack_1d0);
    }
    FUN_100792bd8(this,local_e0);
  }
  Json::Value::~Value(aVStack_1b8);
  if (local_e9 < '\0') {
    operator_delete(local_100);
  }
  if (local_129 < '\0') {
    operator_delete(local_140);
  }
  FUN_100080404(auStack_170);
  local_178 = 0;
  lVar6 = (long)local_190 - (long)local_198;
  puVar1 = local_190;
  while (uVar4 = lVar6 >> 3, local_190 = puVar1, 2 < uVar4) {
    operator_delete((void *)*local_198);
    local_198 = local_198 + 1;
    puVar1 = local_190;
    lVar6 = (long)local_190 - (long)local_198;
  }
  if (uVar4 == 1) {
    local_180 = 0x100;
  }
  else if (uVar4 == 2) {
    local_180 = 0x200;
  }
  puVar7 = local_198;
  if (local_198 != puVar1) {
    do {
      puVar8 = puVar7 + 1;
      operator_delete((void *)*puVar7);
      puVar7 = puVar8;
    } while (puVar8 != puVar1);
    if ((long)local_198 - (long)local_190 != 0) {
      local_190 = (undefined8 *)
                  ((long)local_190 + (((long)local_198 - (long)local_190) + 7U & 0xfffffffffffffff8)
                  );
    }
  }
  if (local_1a0 != (undefined8 *)0x0) {
    operator_delete(local_1a0);
  }
  local_e0[0] = &PTR_FUN_100eec9b0;
  local_1a0 = &local_68;
  FUN_1000807f0(&local_1a0,local_68);
  return;
}



// ==== HandleGetWorldsInfo @ 1007d6020 ====

/* WARNING: Removing unreachable block (ram,0x0001007d6768) */
/* WARNING: Removing unreachable block (ram,0x0001007d64a8) */
/* WARNING: Removing unreachable block (ram,0x0001007d66e0) */
/* WARNING: Removing unreachable block (ram,0x0001007d6758) */
/* WARNING: Removing unreachable block (ram,0x0001007d6730) */
/* WARNING: Removing unreachable block (ram,0x0001007d646c) */
/* XPlayerLib::GLXWebComponent::HandleGetWorldsInfo() */

void __thiscall XPlayerLib::GLXWebComponent::HandleGetWorldsInfo(GLXWebComponent *this)

{
  undefined8 *puVar1;
  char *pcVar2;
  void *pvVar3;
  int *piVar4;
  bool bVar5;
  int iVar6;
  uint uVar7;
  ulong uVar8;
  Value *pVVar9;
  long lVar10;
  long *plVar11;
  long *plVar12;
  int *piVar13;
  undefined8 *puVar14;
  int *piVar16;
  uint uVar17;
  ulong uVar18;
  void *local_2b8;
  undefined8 uStack_2b0;
  long local_2a8;
  char *local_2a0;
  long lStack_298;
  long local_290;
  void *local_288;
  undefined8 uStack_280;
  long local_278;
  Value aVStack_270 [24];
  void *local_258;
  void *local_250;
  Value aVStack_240 [24];
  Value aVStack_228 [24];
  int local_210;
  undefined4 uStack_20c;
  char *local_208;
  long lStack_200;
  long local_1f8;
  undefined1 auStack_1f0 [8];
  undefined8 local_1e8;
  long local_1e0;
  int local_1d8;
  Value aVStack_1d0 [24];
  int *local_1b8;
  undefined8 *local_1b0;
  undefined8 *local_1a8;
  undefined8 local_198;
  undefined8 local_190;
  undefined1 auStack_188 [48];
  void *local_158;
  char local_141;
  void *local_118;
  char local_101;
  undefined **local_f8 [7];
  string local_c0 [24];
  string local_a8 [32];
  int *local_88;
  int *local_80;
  int *local_78;
  undefined1 *local_70 [2];
  undefined8 *puVar15;
  
  FUN_10008058c(local_f8,0,0xe);
  local_f8[0] = &PTR_thunk_FUN_1007dd5e4_100eec5f8;
  local_88 = (int *)0x0;
  local_80 = (int *)0x0;
  local_78 = (int *)0x0;
  Json::Reader::Reader((Reader *)&local_1b8);
  Json::Value::Value(aVStack_1d0,0);
  uVar8 = Json::Reader::parse((Reader *)&local_1b8,(string *)(this + 0x98),aVStack_1d0,true);
  if ((uVar8 & 1) != 0) {
    pVVar9 = (Value *)Json::Value::operator[](aVStack_1d0,"status");
    uVar8 = Json::Value::isNull(pVVar9);
    if ((uVar8 & 1) == 0) {
      Json::Value::operator[](aVStack_1d0,"status");
      Json::Value::asString();
      std::string::operator=(local_c0,(string *)&local_210);
      if (lStack_200 < 0) {
        operator_delete((void *)CONCAT44(uStack_20c,local_210));
      }
    }
    pVVar9 = (Value *)Json::Value::operator[](aVStack_1d0,"msg");
    uVar8 = Json::Value::isNull(pVVar9);
    if ((uVar8 & 1) == 0) {
      Json::Value::operator[](aVStack_1d0,"msg");
      Json::Value::asString();
      std::string::operator=(local_a8,(string *)&local_210);
      if (lStack_200 < 0) {
        operator_delete((void *)CONCAT44(uStack_20c,local_210));
      }
    }
    pVVar9 = (Value *)Json::Value::operator[](aVStack_1d0,"list");
    uVar8 = Json::Value::isNull(pVVar9);
    if ((uVar8 & 1) == 0) {
      pVVar9 = (Value *)Json::Value::operator[](aVStack_1d0,"list");
      iVar6 = Json::Value::isArray(pVVar9);
      if (iVar6 != 0) {
        pVVar9 = (Value *)Json::Value::operator[](aVStack_1d0,"list");
        uVar7 = Json::Value::size(pVVar9);
        if (uVar7 != 0) {
          uVar17 = 0;
          do {
            FUN_1007dd53c(&local_210);
            pVVar9 = (Value *)Json::Value::operator[](aVStack_1d0,"list");
            pVVar9 = (Value *)Json::Value::operator[](pVVar9,uVar17);
            Json::Value::Value(aVStack_228,pVVar9);
            pVVar9 = (Value *)Json::Value::operator[](aVStack_228,"id");
            uVar8 = Json::Value::isNull(pVVar9);
            if ((uVar8 & 1) == 0) {
              Json::Value::operator[](aVStack_228,"id");
              Json::Value::asString();
              pcVar2 = local_2a0;
              if (local_290 < 0) {
                local_210 = _atoi(local_2a0);
                operator_delete(pcVar2);
              }
              else {
                local_210 = _atoi((char *)&local_2a0);
              }
            }
            pVVar9 = (Value *)Json::Value::operator[](aVStack_228,"name");
            uVar8 = Json::Value::isNull(pVVar9);
            if ((uVar8 & 1) == 0) {
              Json::Value::operator[](aVStack_228,"name");
              Json::Value::asString();
              if (local_1f8 < 0) {
                operator_delete(local_208);
              }
              lStack_200 = lStack_298;
              local_208 = local_2a0;
              local_1f8 = local_290;
            }
            pVVar9 = (Value *)Json::Value::operator[](aVStack_228,"load_rate");
            uVar8 = Json::Value::isNull(pVVar9);
            if ((uVar8 & 1) == 0) {
              Json::Value::operator[](aVStack_228,"load_rate");
              Json::Value::asString();
              pcVar2 = local_2a0;
              if (local_290 < 0) {
                local_1d8 = _atoi(local_2a0);
                operator_delete(pcVar2);
              }
              else {
                local_1d8 = _atoi((char *)&local_2a0);
              }
            }
            pVVar9 = (Value *)Json::Value::operator[](aVStack_228,"multi_lang");
            Json::Value::Value(aVStack_240,pVVar9);
            uVar8 = Json::Value::isNull(aVStack_240);
            if ((((uVar8 & 1) == 0) && (iVar6 = Json::Value::isArray(aVStack_240), iVar6 != 0)) &&
               (iVar6 = Json::Value::size(aVStack_240), iVar6 != 0)) {
              pVVar9 = (Value *)Json::Value::operator[](aVStack_240,0);
              uVar8 = Json::Value::isNull(pVVar9);
              if ((uVar8 & 1) == 0) {
                pVVar9 = (Value *)Json::Value::operator[](aVStack_240,0);
                Json::Value::operator=(aVStack_240,pVVar9);
                Json::Value::getMemberNames();
                if (local_250 != local_258) {
                  uVar8 = 0;
                  uVar18 = 1;
                  do {
                    pVVar9 = (Value *)Json::Value::operator[]
                                                (aVStack_240,
                                                 (string *)((long)local_258 + uVar8 * 0x18));
                    Json::Value::Value(aVStack_270,pVVar9);
                    pvVar3 = local_258;
                    Json::Value::asString();
                    plVar11 = (long *)((long)pvVar3 + uVar8 * 0x18);
                    if (*(char *)((long)plVar11 + 0x17) < '\0') {
                      FUN_10000f614(&local_2a0,*plVar11,plVar11[1]);
                    }
                    else {
                      lStack_298 = plVar11[1];
                      local_2a0 = (char *)*plVar11;
                      local_290 = plVar11[2];
                    }
                    uStack_280 = uStack_2b0;
                    local_288 = local_2b8;
                    local_278 = local_2a8;
                    uStack_2b0 = 0;
                    local_2a8 = 0;
                    local_2b8 = (void *)0x0;
                    local_70[0] = auStack_1f0;
                    FUN_10070be54(local_70,&local_2a0,&local_2a0);
                    if (local_278 < 0) {
                      operator_delete(local_288);
                    }
                    if (local_290 < 0) {
                      operator_delete(local_2a0);
                    }
                    Json::Value::~Value(aVStack_270);
                    uVar8 = ((long)local_250 - (long)local_258 >> 3) * -0x5555555555555555;
                    bVar5 = uVar18 <= uVar8;
                    lVar10 = uVar8 - uVar18;
                    uVar8 = uVar18;
                    uVar18 = (ulong)((int)uVar18 + 1);
                  } while (bVar5 && lVar10 != 0);
                }
                if (local_258 != (void *)0x0) {
                  for (; local_258 != local_250; local_250 = (void *)((long)local_250 + -0x18)) {
                  }
                  local_250 = local_258;
                  operator_delete(local_258);
                }
              }
            }
            piVar4 = local_80;
            if (local_80 < local_78) {
              *local_80 = local_210;
              if (local_1f8 < 0) {
                FUN_10000f614(local_80 + 2,local_208,lStack_200);
              }
              else {
                *(long *)(local_80 + 6) = local_1f8;
                *(long *)(local_80 + 4) = lStack_200;
                *(char **)(local_80 + 2) = local_208;
              }
              plVar11 = (long *)(piVar4 + 10);
              *plVar11 = 0;
              piVar16 = piVar4 + 8;
              *(long **)piVar16 = plVar11;
              piVar4[0xc] = 0;
              piVar4[0xd] = 0;
              if (local_1e0 != 0) {
                lVar10 = FUN_100080870(piVar16,local_1e8,piVar16);
                *plVar11 = lVar10;
                *(long **)(lVar10 + 0x10) = plVar11;
                plVar11 = (long *)*plVar11;
                do {
                  plVar12 = plVar11;
                  plVar11 = (long *)*plVar12;
                } while (plVar11 != (long *)0x0);
                *(long **)(piVar4 + 8) = plVar12;
                *(long *)(piVar4 + 0xc) = local_1e0;
              }
              piVar4[0xe] = local_1d8;
              local_80 = piVar4 + 0x10;
            }
            else {
              local_80 = (int *)FUN_1007e163c(&local_88,&local_210);
            }
            Json::Value::~Value(aVStack_240);
            Json::Value::~Value(aVStack_228);
            local_2a0 = (char *)&local_1e8;
            FUN_1000807f0(&local_2a0,local_1e8);
            if (local_1f8 < 0) {
              operator_delete(local_208);
            }
            uVar17 = uVar17 + 1;
          } while (uVar17 != uVar7);
        }
      }
    }
    FUN_100792bd8(this,local_f8);
  }
  Json::Value::~Value(aVStack_1d0);
  if (local_101 < '\0') {
    operator_delete(local_118);
  }
  if (local_141 < '\0') {
    operator_delete(local_158);
  }
  FUN_100080404(auStack_188);
  local_190 = 0;
  lVar10 = (long)local_1a8 - (long)local_1b0;
  puVar1 = local_1a8;
  while (uVar8 = lVar10 >> 3, local_1a8 = puVar1, 2 < uVar8) {
    operator_delete((void *)*local_1b0);
    local_1b0 = local_1b0 + 1;
    puVar1 = local_1a8;
    lVar10 = (long)local_1a8 - (long)local_1b0;
  }
  if (uVar8 == 1) {
    local_198 = 0x100;
  }
  else if (uVar8 == 2) {
    local_198 = 0x200;
  }
  puVar14 = local_1b0;
  if (local_1b0 != puVar1) {
    do {
      puVar15 = puVar14 + 1;
      operator_delete((void *)*puVar14);
      puVar14 = puVar15;
    } while (puVar15 != puVar1);
    if ((long)local_1b0 - (long)local_1a8 != 0) {
      local_1a8 = (undefined8 *)
                  ((long)local_1a8 + (((long)local_1b0 - (long)local_1a8) + 7U & 0xfffffffffffffff8)
                  );
    }
  }
  if (local_1b8 != (int *)0x0) {
    operator_delete(local_1b8);
  }
  piVar4 = local_88;
  local_f8[0] = &PTR_thunk_FUN_1007dd5e4_100eec5f8;
  if (local_88 != (int *)0x0) {
    if (local_88 != local_80) {
      piVar16 = local_80 + -6;
      do {
        local_1b8 = piVar16;
        FUN_1000807f0(&local_1b8,*(undefined8 *)piVar16);
        piVar13 = piVar16 + -10;
        piVar16 = piVar16 + -0x10;
      } while (piVar13 != piVar4);
    }
    local_80 = piVar4;
    operator_delete(local_88);
  }
  return;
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



