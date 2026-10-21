// ==== HandleGuildMsg @ 100027830 ====

/* WARNING: Type propagation algorithm not settling */
/* CGameSession::HandleGuildMsg(INetPacket&) */

void __thiscall CGameSession::HandleGuildMsg(CGameSession *this,INetPacket *param_1)

{
  uint uVar1;
  ushort uVar2;
  undefined *puVar3;
  int iVar4;
  char *pcVar5;
  undefined8 *******pppppppuVar6;
  uint uVar7;
  ulong uVar8;
  long lVar9;
  void *unaff_x21;
  ulong uVar10;
  ulong uVar11;
  undefined8 *******local_338;
  undefined8 local_330;
  undefined8 local_328;
  void *local_320;
  undefined8 uStack_318;
  long local_310;
  undefined8 *local_308;
  undefined8 *local_300;
  undefined8 *local_2f8;
  undefined4 *local_2f0;
  undefined1 *local_2e8;
  undefined8 local_2e0;
  undefined8 local_2d8;
  undefined1 *local_2d0;
  undefined8 local_2c8;
  ulong local_2c0;
  void *local_2b8;
  undefined8 uStack_2b0;
  long local_2a8;
  undefined8 **local_2a0;
  undefined4 **ppuStack_298;
  undefined8 **local_290;
  undefined8 *local_288;
  undefined8 ******local_280;
  undefined8 uStack_278;
  undefined8 uStack_270;
  undefined8 uStack_268;
  undefined8 local_260;
  undefined8 uStack_258;
  undefined8 uStack_250;
  undefined8 uStack_248;
  undefined8 local_240;
  undefined8 uStack_238;
  undefined8 uStack_230;
  undefined8 uStack_228;
  undefined8 local_220;
  undefined8 uStack_218;
  undefined8 uStack_210;
  undefined8 uStack_208;
  undefined8 local_200;
  undefined8 uStack_1f8;
  undefined8 uStack_1f0;
  undefined8 uStack_1e8;
  undefined8 local_1e0;
  undefined8 uStack_1d8;
  undefined8 uStack_1d0;
  undefined8 uStack_1c8;
  undefined8 local_1c0;
  undefined8 uStack_1b8;
  undefined8 uStack_1b0;
  undefined8 uStack_1a8;
  undefined8 local_1a0;
  undefined8 uStack_198;
  undefined8 uStack_190;
  undefined8 uStack_188;
  undefined8 local_180;
  undefined8 uStack_178;
  undefined8 uStack_170;
  undefined8 uStack_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined8 uStack_150;
  undefined8 uStack_148;
  undefined8 local_140;
  undefined8 uStack_138;
  undefined8 uStack_130;
  undefined8 uStack_128;
  undefined8 local_120;
  undefined8 uStack_118;
  undefined8 uStack_110;
  undefined8 uStack_108;
  undefined8 local_100;
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  undefined8 uStack_e8;
  undefined8 local_e0;
  undefined8 uStack_d8;
  undefined8 uStack_d0;
  undefined8 uStack_c8;
  undefined8 local_c0;
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined8 local_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  undefined8 local_78;
  undefined8 local_70;
  undefined8 local_68;
  undefined8 local_60;
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  uStack_2b0 = 0;
  local_2d0 = (undefined1 *)0x0;
  local_2c8 = 0;
  local_2c0 = 0;
  local_2e8 = (undefined1 *)0x0;
  local_2e0 = 0;
  local_2d8 = 0;
  uVar10 = *(ulong *)(param_1 + 0x18) + 4;
  uVar11 = *(ulong *)(param_1 + 0x28);
  uVar8 = *(ulong *)(param_1 + 0x18);
  if (uVar10 <= uVar11) {
    *(ulong *)(param_1 + 0x18) = uVar10;
    uVar8 = uVar10;
  }
  uVar10 = uVar8 + 2;
  if (uVar11 < uVar10) {
    local_2b8 = (void *)0x0;
    local_2a8 = 0;
    uVar10 = uVar8;
  }
  else {
    uVar8 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar10;
    local_2b8 = (void *)0x0;
    local_2a8 = 0;
    if ((uVar8 != 0) && (uVar8 <= uVar11 - uVar10)) {
      unaff_x21 = operator_new__(uVar8);
      if (uVar10 + uVar8 <= uVar11) {
        _memcpy(unaff_x21,(void *)(*(long *)(param_1 + 0x10) + uVar10),uVar8);
        *(ulong *)(param_1 + 0x18) = uVar10 + uVar8;
      }
      std::string::append((char *)&local_2b8,(ulong)unaff_x21);
      operator_delete__(unaff_x21);
      uVar10 = *(ulong *)(param_1 + 0x18);
      uVar11 = *(ulong *)(param_1 + 0x28);
    }
  }
  uVar8 = uVar10 + 2;
  if (uVar11 < uVar8) {
    uVar7 = 0;
    uVar8 = uVar10;
    if ((long)local_2c0 < 0) goto LAB_100027960;
LAB_100027938:
    local_2d0 = (undefined1 *)((ulong)local_2d0 & 0xffffffffffffff00);
    local_2c0 = local_2c0 & 0xffffffffffffff;
  }
  else {
    uVar7 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar8;
    if (-1 < (long)local_2c0) goto LAB_100027938;
LAB_100027960:
    *local_2d0 = 0;
    local_2c8 = 0;
    uVar8 = *(ulong *)(param_1 + 0x18);
    uVar11 = *(ulong *)(param_1 + 0x28);
  }
  if ((uVar7 != 0) && (uVar10 = (ulong)uVar7, uVar10 <= uVar11 - uVar8)) {
    if ((long)local_2c0 < 0) {
      *local_2d0 = 0;
      local_2c8 = 0;
    }
    else {
      local_2d0 = (undefined1 *)((ulong)local_2d0 & 0xffffffffffffff00);
      local_2c0 = local_2c0 & 0xffffffffffffff;
    }
    unaff_x21 = operator_new__(uVar10);
    uVar11 = *(long *)(param_1 + 0x18) + uVar10;
    if (uVar11 <= *(ulong *)(param_1 + 0x28)) {
      _memcpy(unaff_x21,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar10);
      *(ulong *)(param_1 + 0x18) = uVar11;
    }
    std::string::append((char *)&local_2d0,(ulong)unaff_x21);
    operator_delete__(unaff_x21);
    uVar8 = *(ulong *)(param_1 + 0x18);
    uVar11 = *(ulong *)(param_1 + 0x28);
  }
  uVar10 = uVar8 + 2;
  if (uVar11 < uVar10) {
    uVar7 = 0;
    uVar10 = uVar8;
    if ((long)local_2d8 < 0) goto LAB_100027a40;
LAB_100027a18:
    local_2e8 = (undefined1 *)((ulong)local_2e8 & 0xffffffffffffff00);
    local_2d8 = local_2d8 & 0xffffffffffffff;
  }
  else {
    uVar7 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar10;
    if (-1 < (long)local_2d8) goto LAB_100027a18;
LAB_100027a40:
    *local_2e8 = 0;
    local_2e0 = 0;
    uVar10 = *(ulong *)(param_1 + 0x18);
    uVar11 = *(ulong *)(param_1 + 0x28);
  }
  if ((uVar7 != 0) && (uVar8 = (ulong)uVar7, uVar8 <= uVar11 - uVar10)) {
    if ((long)local_2d8 < 0) {
      *local_2e8 = 0;
      local_2e0 = 0;
    }
    else {
      local_2e8 = (undefined1 *)((ulong)local_2e8 & 0xffffffffffffff00);
      local_2d8 = local_2d8 & 0xffffffffffffff;
    }
    unaff_x21 = operator_new__(uVar8);
    uVar10 = *(long *)(param_1 + 0x18) + uVar8;
    if (uVar10 <= *(ulong *)(param_1 + 0x28)) {
      _memcpy(unaff_x21,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar8);
      *(ulong *)(param_1 + 0x18) = uVar10;
    }
    std::string::append((char *)&local_2e8,(ulong)unaff_x21);
    operator_delete__(unaff_x21);
    uVar10 = *(ulong *)(param_1 + 0x18);
    uVar11 = *(ulong *)(param_1 + 0x28);
  }
  uVar7 = (uint)unaff_x21;
  if (uVar10 + 4 <= uVar11) {
    uVar7 = *(uint *)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar10 + 4;
  }
  lVar9 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178);
  if ((lVar9 == 0) || ((*(byte *)(lVar9 + 0x7fc) & 1) == 0)) goto LAB_100027ea8;
  local_78 = CStringManager::GetString(0x32b);
  local_70 = CStringManager::GetString(0x32c);
  local_68 = CStringManager::GetString(0x32d);
  local_60 = CStringManager::GetString(0x32e);
  uStack_98 = 0;
  local_a0 = 0;
  uStack_88 = 0;
  uStack_90 = 0;
  uStack_b8 = 0;
  local_c0 = 0;
  uStack_a8 = 0;
  uStack_b0 = 0;
  uStack_d8 = 0;
  local_e0 = 0;
  uStack_c8 = 0;
  uStack_d0 = 0;
  uStack_f8 = 0;
  local_100 = 0;
  uStack_e8 = 0;
  uStack_f0 = 0;
  uStack_118 = 0;
  local_120 = 0;
  uStack_108 = 0;
  uStack_110 = 0;
  uStack_138 = 0;
  local_140 = 0;
  uStack_128 = 0;
  uStack_130 = 0;
  uStack_158 = 0;
  local_160 = 0;
  uStack_148 = 0;
  uStack_150 = 0;
  uStack_178 = 0;
  local_180 = 0;
  uStack_168 = 0;
  uStack_170 = 0;
  uStack_198 = 0;
  local_1a0 = 0;
  uStack_188 = 0;
  uStack_190 = 0;
  uStack_1b8 = 0;
  local_1c0 = 0;
  uStack_1a8 = 0;
  uStack_1b0 = 0;
  uStack_1d8 = 0;
  local_1e0 = 0;
  uStack_1c8 = 0;
  uStack_1d0 = 0;
  uStack_1f8 = 0;
  local_200 = 0;
  uStack_1e8 = 0;
  uStack_1f0 = 0;
  uStack_218 = 0;
  local_220 = 0;
  uStack_208 = 0;
  uStack_210 = 0;
  uStack_238 = 0;
  local_240 = 0;
  uStack_228 = 0;
  uStack_230 = 0;
  uStack_258 = 0;
  local_260 = 0;
  uStack_248 = 0;
  uStack_250 = 0;
  uStack_278 = 0;
  local_280 = (undefined8 ******)0x0;
  uStack_268 = 0;
  uStack_270 = 0;
  local_2f8 = (undefined8 *)0x0;
  local_2f0 = (undefined4 *)0x0;
  local_308 = (undefined8 *)0x0;
  local_300 = (undefined8 *)0x0;
  local_320 = (void *)0x0;
  uStack_318 = 0;
  local_310 = 0;
  local_338 = (undefined8 *******)0x0;
  local_330 = 0;
  local_328 = 0;
  uVar2 = *(ushort *)(param_1 + 0x30);
  if (uVar2 < 0x871) {
    if (uVar2 == 0x86e) {
      pcVar5 = (char *)CStringManager::GetString(0x543);
      goto LAB_100027de8;
    }
    if (uVar2 == 0x86f) {
      pcVar5 = (char *)CStringManager::GetString(0x544);
      _snprintf((char *)&local_280,0x200,pcVar5);
      std::string::assign((char *)&local_320);
      TextParserImpl::Parse
                (*(TextParserImpl **)PTR_s_instance_100f7db10,(string *)&local_320,
                 (string *)&local_338);
    }
    else {
      if (uVar2 != 0x870) goto joined_r0x000100027f2c;
      uVar1 = (uint)local_2e0;
      if (-1 < (long)local_2d8) {
        uVar1 = (uint)local_2d8._7_1_;
      }
      if (((int)uVar1 < 1) && (uVar7 < 4)) {
        std::string::assign((char *)&local_2e8);
      }
      CStringManager::GetString(0x545);
      std::string::assign((char *)&local_320);
      local_2f0 = operator_new(0x28);
      *local_2f0 = 0;
      *(undefined8 *)(local_2f0 + 4) = 0;
      *(undefined8 *)(local_2f0 + 6) = 0;
      local_2f0[8] = 0;
      *(undefined8 *)(local_2f0 + 2) = 0;
      std::string::operator=((string *)(local_2f0 + 2),(string *)&local_2b8);
      local_2a0 = &local_288;
      ppuStack_298 = &local_2f0;
      local_290 = &local_308;
      local_288 = local_300;
      if (local_300 < local_2f8) {
        *local_300 = local_2f0;
        local_300 = local_300 + 1;
      }
      else {
        FUN_100015a00(&local_2a0);
        local_300 = local_288;
      }
      local_2f0 = operator_new(0x28);
      *local_2f0 = 0;
      *(undefined8 *)(local_2f0 + 4) = 0;
      *(undefined8 *)(local_2f0 + 6) = 0;
      local_2f0[8] = 0;
      *(undefined8 *)(local_2f0 + 2) = 0;
      std::string::operator=((string *)(local_2f0 + 2),(string *)&local_2d0);
      local_2a0 = &local_288;
      ppuStack_298 = &local_2f0;
      local_290 = &local_308;
      local_288 = local_300;
      if (local_300 < local_2f8) {
        *local_300 = local_2f0;
        local_300 = local_300 + 1;
      }
      else {
        FUN_100015a00(&local_2a0);
        local_300 = local_288;
      }
      local_2f0 = operator_new(0x28);
      *local_2f0 = 0;
      *(undefined8 *)(local_2f0 + 4) = 0;
      *(undefined8 *)(local_2f0 + 6) = 0;
      local_2f0[8] = 0;
      *(undefined8 *)(local_2f0 + 2) = 0;
      std::string::operator=((string *)(local_2f0 + 2),(string *)&local_2e8);
      local_2a0 = &local_288;
      ppuStack_298 = &local_2f0;
      local_290 = &local_308;
      local_288 = local_300;
      if (local_300 < local_2f8) {
        *local_300 = local_2f0;
        local_300 = local_300 + 1;
      }
      else {
        FUN_100015a00(&local_2a0);
        local_300 = local_288;
      }
      puVar3 = PTR_s_instance_100f7db10;
      TextParserImpl::Parse
                (*(TextParserImpl **)PTR_s_instance_100f7db10,(string *)&local_320,
                 (string *)&local_338,(vector *)&local_308);
      std::string::operator=((string *)&local_320,(string *)&local_338);
      TextParserImpl::Parse(*(TextParserImpl **)puVar3,(string *)&local_320,(string *)&local_338);
    }
LAB_100027df4:
    if (local_328 < 0) {
      pppppppuVar6 = local_338;
      if ((int)local_330 < 1) {
        pppppppuVar6 = &local_280;
      }
    }
    else {
      pppppppuVar6 = &local_280;
      if (local_328._7_1_ != '\0') {
        pppppppuVar6 = &local_338;
      }
    }
    IGM::ReceiveMsg(lVar9,4,0,"",0,"",pppppppuVar6,"",0xffffffff);
    iVar4 = (**(code **)(**(long **)(*(long *)PTR_s_instance_100f7db78 + 0x4f0) + 0xa0))();
    if (iVar4 != 0) {
      SendGetGuildMemberInfo(*(CGameSession **)PTR_s_instance_100f7da70);
    }
    if (local_328 < 0) {
      operator_delete(local_338);
    }
  }
  else {
    if (0x872 < uVar2) {
      if (uVar2 == 0x873) {
        pcVar5 = (char *)CStringManager::GetString(0x548);
      }
      else {
        if (uVar2 != 0x876) goto joined_r0x000100027f2c;
        pcVar5 = (char *)CStringManager::GetString(0x67c);
      }
LAB_100027de8:
      _snprintf((char *)&local_280,0x200,pcVar5);
      goto LAB_100027df4;
    }
    if (uVar2 == 0x871) {
      pcVar5 = (char *)CStringManager::GetString(0x546);
      goto LAB_100027de8;
    }
    if (uVar2 == 0x872) {
      pcVar5 = (char *)CStringManager::GetString(0x547);
      goto LAB_100027de8;
    }
  }
joined_r0x000100027f2c:
  if (local_310 < 0) {
    operator_delete(local_320);
  }
  if (local_308 != (undefined8 *)0x0) {
    local_300 = local_308;
    operator_delete(local_308);
  }
LAB_100027ea8:
  if ((long)local_2d8 < 0) {
    operator_delete(local_2e8);
  }
  if ((long)local_2c0 < 0) {
    operator_delete(local_2d0);
  }
  if (local_2a8 < 0) {
    operator_delete(local_2b8);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_58) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
