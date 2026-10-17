// refs to 0x100cbd65a:
//   from 1007d08dc  in Update @ 1007d06a4
// refs to 0x100cbd66e:
//   from 1007d0914  in Update @ 1007d06a4
// refs to 0x100cbc20a:
//   from 1007a8a18  in Update @ 1007a89b4
//   from 1007a8a3c  in Update @ 1007a89b4
//   from 1007d0a98  in Update @ 1007d06a4
//   from 1007d0ab8  in Update @ 1007d06a4
// refs to 0x100c90ad0:
//   from 10004088c  in HandleConsumedInfo @ 100040828

// ==== Update @ 1007d06a4 ====

/* WARNING: Removing unreachable block (ram,0x0001007d0bd8) */
/* WARNING: Removing unreachable block (ram,0x0001007d0ba4) */
/* WARNING: Removing unreachable block (ram,0x0001007d0b6c) */
/* WARNING: Removing unreachable block (ram,0x0001007d1100) */
/* WARNING: Removing unreachable block (ram,0x0001007d0e08) */
/* WARNING: Removing unreachable block (ram,0x0001007d0ae0) */
/* WARNING: Type propagation algorithm not settling */
/* XPlayerLib::GLXWebComponent::Update() */

undefined8 __thiscall XPlayerLib::GLXWebComponent::Update(GLXWebComponent *this)

{
  GLXWebComponent *pGVar1;
  undefined ********ppppppppuVar2;
  undefined8 *puVar3;
  undefined8 *******pppppppuVar4;
  int iVar5;
  __darwin_ct_rune_t _Var6;
  undefined ********ppppppppuVar7;
  ulong uVar8;
  long lVar9;
  undefined8 *puVar10;
  string *psVar12;
  void *local_2a8 [2];
  char local_291;
  undefined ********local_290;
  undefined7 uStack_288;
  undefined4 uStack_281;
  uint uStack_27d;
  byte bStack_279;
  string asStack_278 [88];
  Value aVStack_220 [24];
  GLXWebComponent *local_208;
  undefined8 *local_200;
  undefined8 *local_1f8;
  GLXWebComponent *local_1f0;
  undefined8 local_1e8;
  long local_1e0;
  undefined8 local_1d8;
  void *local_1d0;
  char local_1b9;
  void *local_1b8;
  undefined7 local_1a8;
  char cStack_1a1;
  undefined4 local_19c;
  undefined ********local_198;
  undefined8 uStack_190;
  long local_188;
  void *pvStack_180;
  undefined8 local_178;
  long lStack_170;
  undefined ********local_168;
  undefined ********local_160;
  long local_158;
  undefined8 *******local_148;
  undefined8 *******local_140;
  long local_138;
  void *local_130;
  undefined8 uStack_128;
  long local_120;
  undefined8 local_110;
  undefined8 uStack_108;
  undefined8 local_100;
  string local_f0 [8];
  char acStack_e8 [8];
  undefined1 local_e0;
  undefined1 local_d9;
  string local_d0 [8];
  char acStack_c8 [5];
  char acStack_c3 [3];
  char acStack_c0 [5];
  undefined1 local_bb;
  undefined1 local_b9;
  undefined ********local_b0;
  undefined8 uStack_a8;
  undefined8 local_a0;
  undefined8 *******local_98;
  undefined8 *******local_90;
  long local_88;
  undefined8 local_80;
  undefined8 uStack_78;
  undefined8 local_70;
  undefined8 local_60;
  undefined8 uStack_58;
  undefined8 local_50;
  undefined8 *puVar11;
  
  if (*(GLXHttp **)(this + 0x90) != (GLXHttp *)0x0) {
    GLXHttp::Update(*(GLXHttp **)(this + 0x90));
  }
  if (this[0x119] == (GLXWebComponent)0x1) {
    *(undefined2 *)(this + 0x118) = 0;
    if (*(long **)(this + 0x90) != (long *)0x0) {
      (**(code **)(**(long **)(this + 0x90) + 8))();
      *(undefined8 *)(this + 0x90) = 0;
    }
    if (*(long **)(this + 0x120) != (long *)0x0) {
      (**(code **)(**(long **)(this + 0x120) + 8))();
      *(undefined8 *)(this + 0x120) = 0;
    }
    std::string::assign((char *)(this + 0x148));
    local_208 = this + 0x168;
    FUN_1000807f0(&local_208,*(undefined8 *)(this + 0x168));
    *(undefined8 *)(this + 0x168) = 0;
    *(undefined8 *)(this + 0x170) = 0;
    *(GLXWebComponent **)(this + 0x160) = this + 0x168;
    *(undefined8 *)(this + 0x180) = *(undefined8 *)(this + 0x178);
    if (*(int *)(this + 0x140) == 2) {
      FUN_10008058c(&local_208,0,2);
      local_208 = (GLXWebComponent *)&PTR_thunk_FUN_1007dc664_100eec2e8;
      local_160 = (undefined ********)0x0;
      local_158 = 0;
      uStack_190 = 0;
      local_198 = (undefined ********)0x0;
      pvStack_180 = (void *)0x0;
      local_188 = 0;
      lStack_170 = 0;
      local_178 = 0;
      local_168 = (undefined ********)&local_160;
      if ((char)this[0xf7] < '\0') {
        FUN_10000f614(&local_60,*(undefined8 *)(this + 0xe0),*(undefined8 *)(this + 0xe8));
      }
      else {
        uStack_58 = *(undefined8 *)(this + 0xe8);
        local_60 = *(undefined8 *)(this + 0xe0);
        local_50 = *(undefined8 *)(this + 0xf0);
      }
      std::string::operator=((string *)&local_198,(string *)&local_60);
      if ((char)this[0xdf] < '\0') {
        FUN_10000f614(&local_80,*(undefined8 *)(this + 200),*(undefined8 *)(this + 0xd0));
      }
      else {
        uStack_78 = *(undefined8 *)(this + 0xd0);
        local_80 = *(undefined8 *)(this + 200);
        local_70 = *(undefined8 *)(this + 0xd8);
      }
      std::string::operator=((string *)&pvStack_180,(string *)&local_80);
      local_19c = *(undefined4 *)(this + 0x110);
      local_90 = (undefined8 *******)0x0;
      local_88 = 0;
      local_98 = &local_90;
      if (*(long *)(this + 0x108) != 0) {
        local_90 = (undefined8 *******)
                   FUN_100080870(&local_98,*(undefined8 *)(this + 0x100),&local_98);
        local_90[2] = &local_90;
        pppppppuVar4 = local_90;
        do {
          local_98 = pppppppuVar4;
          pppppppuVar4 = (undefined8 *******)*local_98;
        } while ((undefined8 *******)*local_98 != (undefined8 *******)0x0);
        local_88 = *(long *)(this + 0x108);
      }
      if (local_158 == 0) {
        local_160 = (undefined ********)FUN_100080870(&local_168,local_90,&local_168);
        local_168 = (undefined ********)&local_160;
        if (local_160 != (undefined ********)0x0) {
          local_160[2] = (undefined *******)&local_160;
          ppppppppuVar7 = local_160;
          goto joined_r0x0001007d0c5c;
        }
      }
      else {
        local_160 = (undefined ********)FUN_1000806f8(&local_168,local_160,local_90,&local_168);
        local_168 = (undefined ********)&local_160;
        ppppppppuVar7 = local_160;
joined_r0x0001007d0c5c:
        for (; ppppppppuVar7 != (undefined ********)0x0;
            ppppppppuVar7 = (undefined ********)*ppppppppuVar7) {
          local_168 = ppppppppuVar7;
        }
      }
      local_158 = local_88;
      local_290 = (undefined ********)&local_90;
      FUN_1000807f0(&local_290,local_90);
      FUN_100792bd8(this,&local_208);
      local_208 = (GLXWebComponent *)&PTR_thunk_FUN_1007dc664_100eec2e8;
      local_290 = (undefined ********)&local_160;
      FUN_1000807f0(&local_290,local_160);
LAB_1007d0cd8:
      ppppppppuVar7 = local_198;
      if (lStack_170 < 0) {
        operator_delete(pvStack_180);
        ppppppppuVar7 = local_198;
      }
      local_198 = ppppppppuVar7;
      if (-1 < local_188) goto LAB_1007d0d04;
    }
    else {
      Log::trace("GLXWebComponent::Request Failed",3,"web request failed.");
      FUN_10008058c(&local_208,1,*(undefined4 *)(this + 0x140));
      bStack_279 = 0x13;
      uStack_288 = (undefined7)s_web_request_failed__100cbd66e._8_8_;
      uStack_281._0_1_ = SUB81(s_web_request_failed__100cbd66e._8_8_,7);
      uStack_281 = CONCAT31(0x3a6465,(char)uStack_281);
      local_290 = (undefined ********)s_web_request_failed__100cbd66e._0_8_;
      uStack_27d = uStack_27d & 0xffffff00;
      pGVar1 = *(GLXWebComponent **)(this + 0x98);
      if (-1 < (char)this[0xaf]) {
        pGVar1 = this + 0x98;
      }
      std::string::append((char *)&local_290,(ulong)pGVar1);
      if ((char)bStack_279 < '\0') {
        FUN_10000f614(&local_b0,local_290,CONCAT17((char)uStack_281,uStack_288));
      }
      else {
        uStack_a8 = CONCAT17((char)uStack_281,uStack_288);
        local_b0 = local_290;
        local_a0 = CONCAT17(bStack_279,CONCAT43(uStack_27d,uStack_281._1_3_));
      }
      std::string::operator=((string *)&local_1f0,(string *)&local_b0);
      local_1f8 = (undefined8 *)CONCAT44(local_1f8._4_4_,1);
      local_1d8 = *(undefined8 *)(this + 0x120);
      *(undefined4 *)(this + 0x140) = 0;
      FUN_100792bd8(this,&local_208);
      ppppppppuVar7 = local_290;
      if (-1 < (char)bStack_279) goto LAB_1007d0d04;
    }
    operator_delete(ppppppppuVar7);
  }
  else if (this[0x11a] == (GLXWebComponent)0x1) {
    this[0x11a] = (GLXWebComponent)0x0;
    this[0x118] = (GLXWebComponent)0x0;
    if (*(long **)(this + 0x90) != (long *)0x0) {
      (**(code **)(**(long **)(this + 0x90) + 8))();
      *(undefined8 *)(this + 0x90) = 0;
    }
    if (*(long **)(this + 0x120) != (long *)0x0) {
      (**(code **)(**(long **)(this + 0x120) + 8))();
      *(undefined8 *)(this + 0x120) = 0;
    }
    if (*(int *)(this + 0x184) != 0) {
      Log::trace("GLXWebComponent::RequestTimeout",3,"resend when time out.");
      *(int *)(this + 0x184) = *(int *)(this + 0x184) + -1;
      iVar5 = InitHTTP(this);
      if (iVar5 == 0) {
        return 1;
      }
      if ((char)this[0x15f] < '\0') {
        if (*(long *)(this + 0x150) == 0) {
          return 1;
        }
      }
      else if (this[0x15f] == (GLXWebComponent)0x0) {
        return 1;
      }
      if (*(long *)(this + 0x170) == 0) {
        return 1;
      }
      lVar9 = (long)(char)this[0x37];
      if (lVar9 < 0) {
        lVar9 = *(long *)(this + 0x28);
      }
joined_r0x0001007d0f24:
      if (lVar9 != 0) {
        SendAuthenticatedRead(this,(string *)(this + 0x148),(map *)(this + 0x160));
        return 1;
      }
      GLXHttp::SendByGet(*(GLXHttp **)(this + 0x90),(string *)(this + 0x148),(map *)(this + 0x160));
      return 1;
    }
    *(undefined4 *)(this + 0x184) = *(undefined4 *)(this + 0x17c);
    std::string::assign((char *)(this + 0x148));
    local_208 = this + 0x168;
    FUN_1000807f0(&local_208,*(undefined8 *)(this + 0x168));
    *(undefined8 *)(this + 0x168) = 0;
    *(undefined8 *)(this + 0x170) = 0;
    *(GLXWebComponent **)(this + 0x160) = this + 0x168;
    Log::trace("GLXWebComponent::RequestTimeout",3,"web request time out.");
    FUN_10008058c(&local_208,2,*(undefined4 *)(this + 0x140));
    local_b9 = 0x15;
    acStack_c8[0] = s_web_request_time_out__100cbc20a[8];
    acStack_c8[1] = s_web_request_time_out__100cbc20a[9];
    acStack_c8[2] = s_web_request_time_out__100cbc20a[10];
    acStack_c8[3] = s_web_request_time_out__100cbc20a[0xb];
    acStack_c8[4] = s_web_request_time_out__100cbc20a[0xc];
    local_d0[0] = (string)s_web_request_time_out__100cbc20a[0];
    local_d0[1] = (string)s_web_request_time_out__100cbc20a[1];
    local_d0[2] = (string)s_web_request_time_out__100cbc20a[2];
    local_d0[3] = (string)s_web_request_time_out__100cbc20a[3];
    local_d0[4] = (string)s_web_request_time_out__100cbc20a[4];
    local_d0[5] = (string)s_web_request_time_out__100cbc20a[5];
    local_d0[6] = (string)s_web_request_time_out__100cbc20a[6];
    local_d0[7] = (string)s_web_request_time_out__100cbc20a[7];
    acStack_c3[0] = s_web_request_time_out__100cbc20a[0xd];
    acStack_c3[1] = s_web_request_time_out__100cbc20a[0xe];
    acStack_c3[2] = s_web_request_time_out__100cbc20a[0xf];
    acStack_c0[0] = s_web_request_time_out__100cbc20a[0x10];
    acStack_c0[1] = s_web_request_time_out__100cbc20a[0x11];
    acStack_c0[2] = s_web_request_time_out__100cbc20a[0x12];
    acStack_c0[3] = s_web_request_time_out__100cbc20a[0x13];
    acStack_c0[4] = s_web_request_time_out__100cbc20a[0x14];
    local_bb = 0;
    std::string::operator=((string *)&local_1f0,local_d0);
    local_1f8 = (undefined8 *)CONCAT44(local_1f8._4_4_,1);
    local_1d8 = *(undefined8 *)(this + 0x120);
    *(undefined4 *)(this + 0x140) = 0;
    FUN_100792bd8(this,&local_208);
  }
  else {
    if (this[0x11b] != (GLXWebComponent)0x1) {
      if (this[0x118] != (GLXWebComponent)0x1) {
        return 1;
      }
      this[0x118] = (GLXWebComponent)0x0;
      if (*(long **)(this + 0x90) != (long *)0x0) {
        (**(code **)(**(long **)(this + 0x90) + 8))();
        *(undefined8 *)(this + 0x90) = 0;
      }
      if (*(long **)(this + 0x120) != (long *)0x0) {
        (**(code **)(**(long **)(this + 0x120) + 8))();
        *(undefined8 *)(this + 0x120) = 0;
      }
      *(undefined8 *)(this + 0x180) = *(undefined8 *)(this + 0x178);
      std::string::assign((char *)(this + 0x148));
      local_208 = this + 0x168;
      FUN_1000807f0(&local_208,*(undefined8 *)(this + 0x168));
      *(undefined8 *)(this + 0x168) = 0;
      *(undefined8 *)(this + 0x170) = 0;
      *(GLXWebComponent **)(this + 0x160) = this + 0x168;
      if (*(int *)(this + 0x140) != 2) {
        Json::Reader::Reader((Reader *)&local_208);
        Json::Value::Value(aVStack_220,0);
        psVar12 = (string *)(this + 0x98);
        iVar5 = Json::Reader::parse((Reader *)&local_208,psVar12,aVStack_220,true);
        if ((iVar5 == 0) || (uVar8 = Json::Value::isObject(aVStack_220), (uVar8 & 1) == 0)) {
          if (*(int *)(this + 0x140) == 0x25) {
            uVar8 = (ulong)(char)this[0xaf];
            if ((long)uVar8 < 0) {
              uVar8 = *(ulong *)(this + 0xa0);
            }
            if (2 < uVar8) {
              FUN_10008058c(&local_290,0,0x25);
              local_290 = (undefined ********)&PTR_FUN_100eec320;
              if ((char)this[0xaf] < '\0') {
                psVar12 = *(string **)psVar12;
              }
              iVar5 = _atoi((char *)psVar12);
              uStack_281._1_3_ = (undefined3)iVar5;
              uStack_27d._0_1_ = (undefined1)((uint)iVar5 >> 0x18);
              FUN_100792bd8(this,&local_290);
              FUN_10007b3fc(&local_290);
              goto LAB_1007d1024;
            }
          }
          Log::trace("GLXWebComponent::RequestFailed",3,"web side error.");
          FUN_10008058c(&local_290,1,*(undefined4 *)(this + 0x140));
          FUN_10001e3dc(local_2a8,"web side error.");
          std::string::operator=(asStack_278,(string *)local_2a8);
          if (local_291 < '\0') {
            operator_delete(local_2a8[0]);
          }
          uStack_281 = CONCAT31(1,(char)uStack_281);
          uStack_27d = uStack_27d & 0xffffff00;
          *(undefined4 *)(this + 0x140) = 0;
          FUN_100792bd8(this,&local_290);
          FUN_10007b3fc(&local_290);
        }
        else {
          Json::Value::operator[](aVStack_220,"action");
          Json::Value::asString();
          ppppppppuVar2 = local_290;
          ppppppppuVar7 =
               (undefined ********)((long)local_290 + CONCAT17((char)uStack_281,uStack_288));
          if (-1 < (char)bStack_279) {
            ppppppppuVar2 = (undefined ********)&local_290;
            ppppppppuVar7 = (undefined ********)((long)&local_290 + (ulong)bStack_279);
          }
          for (; ppppppppuVar2 != ppppppppuVar7;
              ppppppppuVar2 = (undefined ********)((long)ppppppppuVar2 + 1)) {
            _Var6 = ___tolower((int)*(char *)ppppppppuVar2);
            *(char *)ppppppppuVar2 = (char)_Var6;
          }
          uVar8 = FUN_10007ea30(&local_290,"getlobbyinfo");
          if (((uVar8 & 1) == 0) && (1 < *(int *)(this + 0x140) - 3U)) {
            uVar8 = FUN_10007ea30(&local_290,"getmessages");
            if (((uVar8 & 1) == 0) && (*(int *)(this + 0x140) != 5)) {
              uVar8 = FUN_10007ea30(&local_290,"getserverslist");
              if (((uVar8 & 1) == 0) && (*(int *)(this + 0x140) != 6)) {
                uVar8 = FUN_10007ea30(&local_290,"getusercharacter");
                if (((uVar8 & 1) == 0) && (*(int *)(this + 0x140) != 7)) {
                  uVar8 = FUN_10007ea30(&local_290,"logconnectstatus");
                  if ((((uVar8 & 1) == 0) &&
                      (uVar8 = FUN_10007ea30(&local_290,"addlog"), (uVar8 & 1) == 0)) &&
                     (*(int *)(this + 0x140) != 0x10)) {
                    uVar8 = FUN_10007ea30(&local_290,"loadconsumelist");
                    if (((uVar8 & 1) == 0) && (*(int *)(this + 0x140) != 8)) {
                      uVar8 = FUN_10007ea30(&local_290,"getcoins");
                      if (((uVar8 & 1) == 0) && (*(int *)(this + 0x140) != 9)) {
                        uVar8 = FUN_10007ea30(&local_290,"getcharacterslotinfo");
                        if (((uVar8 & 1) == 0) && (*(int *)(this + 0x140) != 0xb)) {
                          uVar8 = FUN_10007ea30(&local_290,"getconsumedinfo");
                          if (((uVar8 & 1) == 0) && (*(int *)(this + 0x140) != 0xc)) {
                            uVar8 = FUN_10007ea30(&local_290,"unlockcharacterslot");
                            if (((uVar8 & 1) == 0) && (*(int *)(this + 0x140) != 0xd)) {
                              uVar8 = FUN_10007ea30(&local_290,"getworldsinfo");
                              if (((uVar8 & 1) == 0) && (*(int *)(this + 0x140) != 0xe)) {
                                uVar8 = FUN_10007ea30(&local_290,"transfercoins");
                                if (((uVar8 & 1) == 0) && (*(int *)(this + 0x140) != 0xf)) {
                                  uVar8 = FUN_10007ea30(&local_290,"getitemlist");
                                  if (((uVar8 & 1) == 0) && (*(int *)(this + 0x140) != 0x11)) {
                                    uVar8 = FUN_10007ea30(&local_290,"sendgift");
                                    if (((uVar8 & 1) == 0) && (*(int *)(this + 0x140) != 0x12)) {
                                      uVar8 = FUN_10007ea30(&local_290,"getgift");
                                      if (((((uVar8 & 1) == 0) &&
                                           (uVar8 = FUN_10007ea30(&local_290,"getsystemgift"),
                                           (uVar8 & 1) == 0)) && (*(int *)(this + 0x140) != 0x1e))
                                         && (*(int *)(this + 0x140) != 0x13)) {
                                        uVar8 = FUN_10007ea30(&local_290,"cleargift");
                                        if (((uVar8 & 1) == 0) && (*(int *)(this + 0x140) != 0x14))
                                        {
                                          uVar8 = FUN_10007ea30(&local_290,"getcredits");
                                          if (((uVar8 & 1) == 0) && (*(int *)(this + 0x140) != 0x15)
                                             ) {
                                            uVar8 = FUN_10007ea30(&local_290,"getusergamestate");
                                            if (((uVar8 & 1) == 0) &&
                                               (*(int *)(this + 0x140) != 0x16)) {
                                              uVar8 = FUN_10007ea30(&local_290,"setcredits");
                                              if (((uVar8 & 1) == 0) &&
                                                 (*(int *)(this + 0x140) != 0x17)) {
                                                uVar8 = FUN_10007ea30(&local_290,"getconsumedlist");
                                                if (((uVar8 & 1) == 0) &&
                                                   (*(int *)(this + 0x140) != 0x19)) {
                                                  uVar8 = FUN_10007ea30(&local_290,"regconsumption")
                                                  ;
                                                  if (((uVar8 & 1) == 0) &&
                                                     (*(int *)(this + 0x140) != 0x18)) {
                                                    uVar8 = FUN_10007ea30(&local_290,
                                                                          "deleteconsumeitem");
                                                    if (((uVar8 & 1) == 0) &&
                                                       (*(int *)(this + 0x140) != 0x1a)) {
                                                      uVar8 = FUN_10007ea30(&local_290,
                                                                            "sendpropsgift");
                                                      if (((uVar8 & 1) == 0) &&
                                                         (*(int *)(this + 0x140) != 0x1b)) {
                                                        uVar8 = FUN_10007ea30(&local_290,
                                                                              "addeventfeed");
                                                        if (((uVar8 & 1) == 0) &&
                                                           (*(int *)(this + 0x140) != 0x1c)) {
                                                          uVar8 = FUN_10007ea30(&local_290,
                                                                                "geteventfeeds");
                                                          if (((uVar8 & 1) == 0) &&
                                                             (*(int *)(this + 0x140) != 0x1d)) {
                                                            uVar8 = FUN_10007ea30(&local_290,
                                                                                  "refreshtoken");
                                                            if (((uVar8 & 1) == 0) &&
                                                               (*(int *)(this + 0x140) != 0x1f)) {
                                                              uVar8 = FUN_10007ea30(&local_290,
                                                                                    "adddeviceinfo")
                                                              ;
                                                              if (((uVar8 & 1) == 0) &&
                                                                 (*(int *)(this + 0x140) != 0x20)) {
                                                                uVar8 = FUN_10007ea30(&local_290,
                                                                                                                                                                            
                                                  "getorderresult");
                                                  if (((uVar8 & 1) == 0) &&
                                                     (*(int *)(this + 0x140) != 0x21)) {
                                                    uVar8 = FUN_10007ea30(&local_290,"getserverinfo"
                                                                         );
                                                    if (((uVar8 & 1) == 0) &&
                                                       (*(int *)(this + 0x140) != 0x22)) {
                                                      uVar8 = FUN_10007ea30(&local_290,
                                                                            "gettransferblacklist");
                                                      if (((uVar8 & 1) == 0) &&
                                                         (*(int *)(this + 0x140) != 0x24)) {
                                                        uVar8 = FUN_10007ea30(&local_290,
                                                                              "verifytoken");
                                                        if (((uVar8 & 1) != 0) ||
                                                           (*(int *)(this + 0x140) == 0x23)) {
                                                          HandleVerifyToken(this);
                                                        }
                                                      }
                                                      else {
                                                        HandleGetTransferBlacklist(this);
                                                      }
                                                    }
                                                    else {
                                                      HandleGetServerInfo(this);
                                                    }
                                                  }
                                                  else {
                                                    HandleGetOrderResult(this);
                                                  }
                                                  }
                                                  else {
                                                    HandleAddDeviceInfo(this);
                                                  }
                                                  }
                                                  else {
                                                    HandleRefreshToken(this);
                                                  }
                                                  }
                                                  else {
                                                    HandleGetEventFeed(this);
                                                  }
                                                  }
                                                  else {
                                                    HandleAddEventFeed(this);
                                                  }
                                                  }
                                                  else {
                                                    HandleSendPorpsGift(this);
                                                  }
                                                  }
                                                  else {
                                                    HandleDeleteConsumeItem(this);
                                                  }
                                                  }
                                                  else {
                                                    HandleRegConsumption(this);
                                                  }
                                                }
                                                else {
                                                  HandleGetConsumedlist(this);
                                                }
                                              }
                                              else {
                                                HandleSetCredits(this);
                                              }
                                            }
                                            else {
                                              HandleGetUserGameState(this);
                                            }
                                          }
                                          else {
                                            HandleGetCredits(this);
                                          }
                                        }
                                        else {
                                          HandleClearGift(this);
                                        }
                                      }
                                      else {
                                        HandleGetGift(this);
                                      }
                                    }
                                    else {
                                      HandleSendGift(this);
                                    }
                                  }
                                  else {
                                    HandleGetItemList(this);
                                  }
                                }
                                else {
                                  HandleTransferCoins(this);
                                }
                              }
                              else {
                                HandleGetWorldsInfo(this);
                              }
                            }
                            else {
                              HandleUnlockCharacterSlot(this);
                            }
                          }
                          else {
                            HandleGetConsumedInfo(this);
                          }
                        }
                        else {
                          HandleGetCharacterSlotInfo(this);
                        }
                      }
                      else {
                        HandleGetCoins(this);
                      }
                    }
                    else {
                      HandleLoadConsumeList(this);
                    }
                  }
                  else {
                    HandleWriteLog(this);
                  }
                }
                else {
                  HandleGetUserCharactor(this);
                }
              }
              else {
                HandleGetServerList(this);
              }
            }
            else {
              HandleGetMessage(this);
            }
          }
          else {
            HandleGetLobbyInfo(this);
          }
          if ((char)bStack_279 < '\0') {
            operator_delete(local_290);
          }
        }
LAB_1007d1024:
        Json::Value::~Value(aVStack_220);
        if (local_158 < 0) {
          operator_delete(local_168);
        }
        if ((long)local_198 < 0) {
          operator_delete((void *)CONCAT17(cStack_1a1,local_1a8));
        }
        FUN_100080404(&local_1d8);
        local_1e0 = 0;
        lVar9 = (long)local_1f8 - (long)local_200;
        puVar3 = local_1f8;
        while (uVar8 = lVar9 >> 3, local_1f8 = puVar3, 2 < uVar8) {
          operator_delete((void *)*local_200);
          local_200 = local_200 + 1;
          puVar3 = local_1f8;
          lVar9 = (long)local_1f8 - (long)local_200;
        }
        if (uVar8 == 1) {
          local_1e8 = 0x100;
        }
        else if (uVar8 == 2) {
          local_1e8 = 0x200;
        }
        puVar10 = local_200;
        if (local_200 != puVar3) {
          do {
            puVar11 = puVar10 + 1;
            operator_delete((void *)*puVar10);
            puVar10 = puVar11;
          } while (puVar11 != puVar3);
          if ((long)local_200 - (long)local_1f8 != 0) {
            local_1f8 = (undefined8 *)
                        ((long)local_1f8 +
                        (((long)local_200 - (long)local_1f8) + 7U & 0xfffffffffffffff8));
          }
        }
        local_1f0 = local_208;
        if (local_208 == (GLXWebComponent *)0x0) {
          return 1;
        }
        goto LAB_1007d0d40;
      }
      FUN_10008058c(&local_208,0,2);
      local_208 = (GLXWebComponent *)&PTR_thunk_FUN_1007dc664_100eec2e8;
      local_160 = (undefined ********)0x0;
      local_158 = 0;
      uStack_190 = 0;
      local_198 = (undefined ********)0x0;
      pvStack_180 = (void *)0x0;
      local_188 = 0;
      lStack_170 = 0;
      local_178 = 0;
      local_168 = (undefined ********)&local_160;
      if ((char)this[0xf7] < '\0') {
        FUN_10000f614(&local_110,*(undefined8 *)(this + 0xe0),*(undefined8 *)(this + 0xe8));
      }
      else {
        uStack_108 = *(undefined8 *)(this + 0xe8);
        local_110 = *(undefined8 *)(this + 0xe0);
        local_100 = *(undefined8 *)(this + 0xf0);
      }
      std::string::operator=((string *)&local_198,(string *)&local_110);
      if ((char)this[0xdf] < '\0') {
        FUN_10000f614(&local_130,*(undefined8 *)(this + 200),*(undefined8 *)(this + 0xd0));
      }
      else {
        uStack_128 = *(undefined8 *)(this + 0xd0);
        local_130 = *(void **)(this + 200);
        local_120 = *(long *)(this + 0xd8);
      }
      std::string::operator=((string *)&pvStack_180,(string *)&local_130);
      if (local_120 < 0) {
        operator_delete(local_130);
      }
      local_19c = *(undefined4 *)(this + 0x110);
      local_140 = (undefined8 *******)0x0;
      local_138 = 0;
      local_148 = &local_140;
      if (*(long *)(this + 0x108) != 0) {
        local_140 = (undefined8 *******)
                    FUN_100080870(&local_148,*(undefined8 *)(this + 0x100),&local_148);
        local_140[2] = &local_140;
        pppppppuVar4 = local_140;
        do {
          local_148 = pppppppuVar4;
          pppppppuVar4 = (undefined8 *******)*local_148;
        } while ((undefined8 *******)*local_148 != (undefined8 *******)0x0);
        local_138 = *(long *)(this + 0x108);
      }
      if (local_158 == 0) {
        local_160 = (undefined ********)FUN_100080870(&local_168,local_140,&local_168);
        local_168 = (undefined ********)&local_160;
        if (local_160 != (undefined ********)0x0) {
          local_160[2] = (undefined *******)&local_160;
          ppppppppuVar7 = local_160;
          goto joined_r0x0001007d11f4;
        }
      }
      else {
        local_160 = (undefined ********)FUN_1000806f8(&local_168,local_160,local_140,&local_168);
        local_168 = (undefined ********)&local_160;
        ppppppppuVar7 = local_160;
joined_r0x0001007d11f4:
        for (; ppppppppuVar7 != (undefined ********)0x0;
            ppppppppuVar7 = (undefined ********)*ppppppppuVar7) {
          local_168 = ppppppppuVar7;
        }
      }
      local_158 = local_138;
      local_290 = (undefined ********)&local_140;
      FUN_1000807f0(&local_290,local_140);
      FUN_100792bd8(this,&local_208);
      local_208 = (GLXWebComponent *)&PTR_thunk_FUN_1007dc664_100eec2e8;
      local_290 = (undefined ********)&local_160;
      FUN_1000807f0(&local_290,local_160);
      goto LAB_1007d0cd8;
    }
    this[0x11b] = (GLXWebComponent)0x0;
    this[0x118] = (GLXWebComponent)0x0;
    if (*(long **)(this + 0x90) != (long *)0x0) {
      (**(code **)(**(long **)(this + 0x90) + 8))();
      *(undefined8 *)(this + 0x90) = 0;
    }
    if (*(long **)(this + 0x120) != (long *)0x0) {
      (**(code **)(**(long **)(this + 0x120) + 8))();
      *(undefined8 *)(this + 0x120) = 0;
    }
    if (*(int *)(this + 0x180) != 0) {
      Log::trace("GLXWebComponent::RequestTimeout",3,"resend when io error.");
      *(int *)(this + 0x180) = *(int *)(this + 0x180) + -1;
      iVar5 = InitHTTP(this);
      if (iVar5 == 0) {
        return 1;
      }
      if ((char)this[0x15f] < '\0') {
        if (*(long *)(this + 0x150) == 0) {
          return 1;
        }
      }
      else if (this[0x15f] == (GLXWebComponent)0x0) {
        return 1;
      }
      if (*(long *)(this + 0x170) == 0) {
        return 1;
      }
      lVar9 = (long)(char)this[0x37];
      if (lVar9 < 0) {
        lVar9 = *(long *)(this + 0x28);
      }
      goto joined_r0x0001007d0f24;
    }
    *(undefined4 *)(this + 0x180) = *(undefined4 *)(this + 0x178);
    std::string::assign((char *)(this + 0x148));
    local_208 = this + 0x168;
    FUN_1000807f0(&local_208,*(undefined8 *)(this + 0x168));
    *(undefined8 *)(this + 0x168) = 0;
    *(undefined8 *)(this + 0x170) = 0;
    *(GLXWebComponent **)(this + 0x160) = this + 0x168;
    Log::trace("GLXWebComponent::OnSocketIoError",3,"Socket IO error.");
    FUN_10008058c(&local_208,3,*(undefined4 *)(this + 0x140));
    local_d9 = 0x10;
    acStack_e8[0] = s_Socket_IO_error__100cbb0d0[8];
    acStack_e8[1] = s_Socket_IO_error__100cbb0d0[9];
    acStack_e8[2] = s_Socket_IO_error__100cbb0d0[10];
    acStack_e8[3] = s_Socket_IO_error__100cbb0d0[0xb];
    acStack_e8[4] = s_Socket_IO_error__100cbb0d0[0xc];
    acStack_e8[5] = s_Socket_IO_error__100cbb0d0[0xd];
    acStack_e8[6] = s_Socket_IO_error__100cbb0d0[0xe];
    acStack_e8[7] = s_Socket_IO_error__100cbb0d0[0xf];
    local_f0[0] = (string)s_Socket_IO_error__100cbb0d0[0];
    local_f0[1] = (string)s_Socket_IO_error__100cbb0d0[1];
    local_f0[2] = (string)s_Socket_IO_error__100cbb0d0[2];
    local_f0[3] = (string)s_Socket_IO_error__100cbb0d0[3];
    local_f0[4] = (string)s_Socket_IO_error__100cbb0d0[4];
    local_f0[5] = (string)s_Socket_IO_error__100cbb0d0[5];
    local_f0[6] = (string)s_Socket_IO_error__100cbb0d0[6];
    local_f0[7] = (string)s_Socket_IO_error__100cbb0d0[7];
    local_e0 = 0;
    std::string::operator=((string *)&local_1f0,local_f0);
    local_1f8 = (undefined8 *)CONCAT44(local_1f8._4_4_,1);
    local_1d8 = *(undefined8 *)(this + 0x120);
    *(undefined4 *)(this + 0x140) = 0;
    FUN_100792bd8(this,&local_208);
  }
LAB_1007d0d04:
  local_208 = (GLXWebComponent *)&PTR_FUN_100e714e0;
  if (cStack_1a1 < '\0') {
    operator_delete(local_1b8);
  }
  if (local_1b9 < '\0') {
    operator_delete(local_1d0);
  }
  local_208 = (GLXWebComponent *)&PTR_FUN_100e71030;
  if (-1 < local_1e0) {
    return 1;
  }
LAB_1007d0d40:
  operator_delete(local_1f0);
  return 1;
}



// ==== Update @ 1007a89b4 ====

/* XPlayerLib::ServerConfig::Update() */

undefined8 __thiscall XPlayerLib::ServerConfig::Update(ServerConfig *this)

{
  void *local_e0;
  char acStack_d8 [8];
  undefined1 local_d0;
  char local_c9;
  void *local_c0;
  char acStack_b8 [5];
  char acStack_b3 [3];
  char acStack_b0 [5];
  undefined1 local_ab;
  char local_a9;
  undefined **local_a0 [2];
  undefined4 local_90;
  void *local_88 [2];
  char local_71;
  undefined8 local_70;
  void *local_68;
  char local_51;
  void *local_50;
  char local_39;
  
  if (*(GLXHttp **)(this + 0x40) != (GLXHttp *)0x0) {
    GLXHttp::Update(*(GLXHttp **)(this + 0x40));
  }
  if (this[0x62] == (ServerConfig)0x1) {
    this[0x62] = (ServerConfig)0x0;
    this[0x60] = (ServerConfig)0x0;
    if (*(long **)(this + 0x40) != (long *)0x0) {
      (**(code **)(**(long **)(this + 0x40) + 8))();
      *(undefined8 *)(this + 0x40) = 0;
    }
    Log::trace("ServerConfig::RequestTimeout",3,"web request time out.");
    FUN_10008058c(local_a0,2,1);
    local_a9 = '\x15';
    acStack_b8[0] = s_web_request_time_out__100cbc20a[8];
    acStack_b8[1] = s_web_request_time_out__100cbc20a[9];
    acStack_b8[2] = s_web_request_time_out__100cbc20a[10];
    acStack_b8[3] = s_web_request_time_out__100cbc20a[0xb];
    acStack_b8[4] = s_web_request_time_out__100cbc20a[0xc];
    local_c0 = (void *)s_web_request_time_out__100cbc20a._0_8_;
    acStack_b3[0] = s_web_request_time_out__100cbc20a[0xd];
    acStack_b3[1] = s_web_request_time_out__100cbc20a[0xe];
    acStack_b3[2] = s_web_request_time_out__100cbc20a[0xf];
    acStack_b0[0] = s_web_request_time_out__100cbc20a[0x10];
    acStack_b0[1] = s_web_request_time_out__100cbc20a[0x11];
    acStack_b0[2] = s_web_request_time_out__100cbc20a[0x12];
    acStack_b0[3] = s_web_request_time_out__100cbc20a[0x13];
    acStack_b0[4] = s_web_request_time_out__100cbc20a[0x14];
    local_ab = 0;
    std::string::operator=((string *)local_88,(string *)&local_c0);
    if (local_a9 < '\0') {
      operator_delete(local_c0);
    }
    local_90 = 1;
    local_70 = *(undefined8 *)(this + 0x68);
    FUN_100792bd8(this,local_a0);
  }
  else {
    if (this[99] != (ServerConfig)0x1) {
      if (this[0x60] != (ServerConfig)0x1) {
        return 1;
      }
      this[0x60] = (ServerConfig)0x0;
      if (*(long **)(this + 0x40) != (long *)0x0) {
        (**(code **)(**(long **)(this + 0x40) + 8))();
        *(undefined8 *)(this + 0x40) = 0;
      }
      OnUpdateParse(this);
      return 1;
    }
    this[99] = (ServerConfig)0x0;
    this[0x60] = (ServerConfig)0x0;
    if (*(long **)(this + 0x40) != (long *)0x0) {
      (**(code **)(**(long **)(this + 0x40) + 8))();
      *(undefined8 *)(this + 0x40) = 0;
    }
    Log::trace("ServerConfig::OnSocketIoError",3,"Socket IO error.");
    FUN_10008058c(local_a0,3,1);
    local_c9 = '\x10';
    acStack_d8[0] = s_Socket_IO_error__100cbb0d0[8];
    acStack_d8[1] = s_Socket_IO_error__100cbb0d0[9];
    acStack_d8[2] = s_Socket_IO_error__100cbb0d0[10];
    acStack_d8[3] = s_Socket_IO_error__100cbb0d0[0xb];
    acStack_d8[4] = s_Socket_IO_error__100cbb0d0[0xc];
    acStack_d8[5] = s_Socket_IO_error__100cbb0d0[0xd];
    acStack_d8[6] = s_Socket_IO_error__100cbb0d0[0xe];
    acStack_d8[7] = s_Socket_IO_error__100cbb0d0[0xf];
    local_e0 = (void *)s_Socket_IO_error__100cbb0d0._0_8_;
    local_d0 = 0;
    std::string::operator=((string *)local_88,(string *)&local_e0);
    if (local_c9 < '\0') {
      operator_delete(local_e0);
    }
    local_90 = 1;
    local_70 = *(undefined8 *)(this + 0x68);
    FUN_100792bd8(this,local_a0);
  }
  local_a0[0] = &PTR_FUN_100e714e0;
  if (local_39 < '\0') {
    operator_delete(local_50);
  }
  if (local_51 < '\0') {
    operator_delete(local_68);
  }
  local_a0[0] = &PTR_FUN_100e71030;
  if (local_71 < '\0') {
    operator_delete(local_88[0]);
  }
  return 1;
}



// ==== HandleConsumedInfo @ 100040828 ====

/* CGameSession::HandleConsumedInfo(int, int, int, int, int, int, int, int, int, int, int, int, int,
   int, int, int) */

void CGameSession::HandleConsumedInfo
               (int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7,
               int param_8,int param_9,int param_10,int param_11,int param_12,int param_13,
               int param_14,int param_15,int param_16)

{
  ulong uVar1;
  ulong uVar2;
  int iVar3;
  int iVar4;
  undefined *puVar5;
  CGameSession *this;
  undefined8 uVar6;
  char *pcVar7;
  size_t sVar8;
  undefined8 ****ppppuVar9;
  CGameSession *pCVar10;
  WebSession *this_00;
  int iVar11;
  int iVar12;
  int in_stack_0000001c;
  int local_184;
  undefined8 local_180;
  undefined8 ***local_170;
  size_t sStack_168;
  undefined8 local_160;
  long local_70;
  
  this = (CGameSession *)(ulong)(uint)param_1;
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (param_3 == 2) {
    if ((0 < *(int *)(this + 0x11774)) && (this[0x1177c] == (CGameSession)0x1)) {
      *(int *)(this + 0x11774) = *(int *)(this + 0x11774) + -1;
      this[0x1177c] = (CGameSession)0x0;
      if (param_2 != 0) {
        if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
          UnLockUiWhenFinishSubmitLastPurchase(SUB41(param_1,0),true,false,false,0,0,0,0,0);
          return;
        }
        goto LAB_100040d64;
      }
      if ((*(int *)(this + 0x11754) < param_4) ||
         ((param_4 == *(int *)(this + 0x11754) &&
          ((*(int *)(this + 0x11758) < param_5 ||
           ((param_5 == *(int *)(this + 0x11758) && (*(int *)(this + 0x1175c) < param_6)))))))) {
        _printf("CGameSession::HandleConsumedInfo: after submit: year:%d,month:%d,day:%d\n");
        local_180 = CONCAT44(1,param_4);
        iVar12 = param_6;
        local_184 = param_5;
      }
      else {
        local_180 = 0;
        local_184 = 0;
        iVar12 = 0;
      }
      iVar3 = *(int *)(this + 0x1176c);
      if (iVar3 < in_stack_0000001c) {
        _printf("CGameSession::HandleConsumedInfo: after submit: rune stone:%d\n");
        iVar11 = in_stack_0000001c - *(int *)(this + 0x1176c);
      }
      else {
        iVar11 = 0;
      }
      iVar4 = *(int *)(this + 0x11770);
      if (iVar4 < param_13) {
        _printf("CGameSession::HandleConsumedInfo: after submit: gold:%d\n");
      }
      UnLockUiWhenFinishSubmitLastPurchase
                (SUB41(param_1,0),true,SUB81((ulong)local_180 >> 0x20,0),iVar3 < in_stack_0000001c,
                 (uint)(iVar4 < param_13),(int)local_180,local_184,iVar12,iVar11);
      *(int *)(this + 0x11754) = param_4;
      *(int *)(this + 0x11758) = param_5;
      *(int *)(this + 0x1175c) = param_6;
      *(int *)(this + 0x1176c) = in_stack_0000001c;
      *(int *)(this + 0x11770) = param_13;
    }
  }
  else if (param_3 == 1) {
    _printf("LG::CGameSession::HandleConsumedInfo: errCode:%d\n");
    puVar5 = PTR_s_instance_100f7da58;
    if (param_2 == 0) {
      *(int *)(this + 0x11754) = param_4;
      *(int *)(this + 0x11758) = param_5;
      *(int *)(this + 0x1175c) = param_6;
      *(int *)(this + 0x1176c) = in_stack_0000001c;
      *(int *)(this + 0x11770) = param_13;
      _printf(
             "CGameSession::HandleConsumedInfo: current: year:%d,month:%d,day:%d,stone:%d,gold:%d\n"
             );
      ReCreateLobbySession(this,true);
      if ((*(long *)(this + 0x116e8) != 0) && (*(int *)(this + 0x117a4) == 1)) {
        if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
          SendGetLobbyInfo(this,(string *)(this + 0x11860),(string *)(this + 0x11878),
                           (string *)(this + 0x11890));
          return;
        }
        goto LAB_100040d64;
      }
      if ((char)this[0x11877] < '\0') {
        **(undefined1 **)(this + 0x11860) = 0;
        *(undefined8 *)(this + 0x11868) = 0;
      }
      else {
        this[0x11860] = (CGameSession)0x0;
        this[0x11877] = (CGameSession)0x0;
      }
      if ((char)this[0x1188f] < '\0') {
        **(undefined1 **)(this + 0x11878) = 0;
        *(undefined8 *)(this + 0x11880) = 0;
        if (-1 < (char)this[0x118bf]) goto LAB_100040ac0;
LAB_100040ae0:
        **(undefined1 **)(this + 0x118a8) = 0;
        *(undefined8 *)(this + 0x118b0) = 0;
      }
      else {
        this[0x11878] = (CGameSession)0x0;
        this[0x1188f] = (CGameSession)0x0;
        if ((char)this[0x118bf] < '\0') goto LAB_100040ae0;
LAB_100040ac0:
        this[0x118a8] = (CGameSession)0x0;
        this[0x118bf] = (CGameSession)0x0;
      }
      if (*(int *)(this + 0x117a4) == 1) {
        this_00 = *(WebSession **)PTR_s_instance_100f7da58;
        pcVar7 = (char *)Game::GetGLLiveUid(*(Game **)PTR_s_instance_100f7db88);
        sVar8 = _strlen(pcVar7);
        if (0x7ffffffffffffff6 < sVar8) {
LAB_100040d68:
                    /* WARNING: Subroutine does not return */
          FUN_100009bf0();
        }
        if (sVar8 < 0x17) {
          local_160 = CONCAT17((char)sVar8,(undefined7)local_160);
          ppppuVar9 = &local_170;
        }
        else {
          uVar1 = (sVar8 & 0x7ffffffffffffff8) + 8;
          uVar2 = 0x19;
          if (uVar1 != 0x18) {
            uVar2 = uVar1;
          }
          ppppuVar9 = operator_new(uVar2);
          local_160 = uVar2 | 0x8000000000000000;
          local_170 = ppppuVar9;
          sStack_168 = sVar8;
        }
        _memmove(ppppuVar9,pcVar7,sVar8);
        *(undefined1 *)((long)ppppuVar9 + sVar8) = 0;
        WebSession::InitGetCharacterList(this_00,(string *)&local_170);
      }
      else if (*(int *)(this + 0x117a4) == 2) {
        pCVar10 = this + 0x658;
        if ((char)this[0x66f] < '\0') {
          pCVar10 = *(CGameSession **)pCVar10;
        }
        sVar8 = _strlen((char *)pCVar10);
        if (0x7ffffffffffffff6 < sVar8) goto LAB_100040d68;
        if (sVar8 < 0x17) {
          local_160 = CONCAT17((char)sVar8,(undefined7)local_160);
          ppppuVar9 = &local_170;
        }
        else {
          uVar1 = (sVar8 & 0x7ffffffffffffff8) + 8;
          uVar2 = 0x19;
          if (uVar1 != 0x18) {
            uVar2 = uVar1;
          }
          ppppuVar9 = operator_new(uVar2);
          local_160 = uVar2 | 0x8000000000000000;
          local_170 = ppppuVar9;
          sStack_168 = sVar8;
        }
        _memmove(ppppuVar9,pCVar10,sVar8);
        *(undefined1 *)((long)ppppuVar9 + sVar8) = 0;
        HandleLobbyInfo(param_1,(string *)0x0,(ushort)&local_170,
                        (string *)(ulong)*(ushort *)(this + 0x670));
      }
      else {
        local_160 = local_160 & 0xffffffffffffff;
        local_170 = (undefined8 ***)((ulong)local_170 & 0xffffffffffffff00);
        HandleLobbyInfo(param_1,(string *)0x0,(ushort)&local_170,(string *)0x0);
      }
      if ((long)local_160 < 0) {
        operator_delete(local_170);
      }
    }
    else {
      pCVar10 = *(CGameSession **)PTR_s_instance_100f7da70;
      WebSession::GetWebDomain();
      uVar6 = WebSession::GetWebPort(*(WebSession **)puVar5);
      WebLog(pCVar10,0,param_2,&local_170,uVar6);
      if ((long)local_160 < 0) {
        operator_delete(local_170);
      }
      pcVar7 = (char *)CStringManager::GetString(0x208b);
      _sprintf((char *)&local_170,pcVar7);
      Game::SetWarning(*(Game **)PTR_s_instance_100f7db88,(char *)&local_170,
                       *(long *)(this + 0x116e8) == 0,true,0,false);
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
    return;
  }
LAB_100040d64:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



