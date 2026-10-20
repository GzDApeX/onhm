// ==== HandleSummonFailed @ 100061450 ====

/* CGameSession::HandleSummonFailed(INetPacket&) */

void __thiscall CGameSession::HandleSummonFailed(CGameSession *this,INetPacket *param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  void *pvVar4;
  DlgSummon *this_00;
  long lVar5;
  char *pcVar6;
  uint uVar7;
  ulong uVar8;
  ulonglong unaff_x20;
  uint uVar9;
  void *unaff_x21;
  ulong uVar10;
  ulong uVar11;
  ulonglong unaff_x23;
  undefined1 *local_290;
  undefined8 local_288;
  ulong local_280;
  void *local_278;
  undefined8 uStack_270;
  long local_268;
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
  undefined8 local_80;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  uStack_270 = 0;
  local_290 = (undefined1 *)0x0;
  local_288 = 0;
  local_280 = 0;
  uVar8 = *(ulong *)(param_1 + 0x18);
  uVar10 = uVar8 + 8;
  uVar11 = *(ulong *)(param_1 + 0x28);
  if (uVar10 <= uVar11) {
    unaff_x23 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar10;
    uVar8 = uVar10;
  }
  uVar10 = uVar8 + 2;
  if (uVar11 < uVar10) {
    local_278 = (void *)0x0;
    local_268 = 0;
    uVar10 = uVar8;
  }
  else {
    unaff_x20 = (ulonglong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar10;
    local_278 = (void *)0x0;
    local_268 = 0;
    if ((unaff_x20 != 0) && (unaff_x20 <= uVar11 - uVar10)) {
      unaff_x21 = operator_new__(unaff_x20);
      if (uVar10 + unaff_x20 <= uVar11) {
        _memcpy(unaff_x21,(void *)(*(long *)(param_1 + 0x10) + uVar10),unaff_x20);
        *(ulong *)(param_1 + 0x18) = uVar10 + unaff_x20;
      }
      std::string::append((char *)&local_278,(ulong)unaff_x21);
      operator_delete__(unaff_x21);
      uVar10 = *(ulong *)(param_1 + 0x18);
      uVar11 = *(ulong *)(param_1 + 0x28);
    }
  }
  uVar9 = (uint)unaff_x21;
  uVar8 = uVar10 + 8;
  if (uVar8 <= uVar11) {
    unaff_x20 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar8;
    uVar10 = uVar8;
  }
  uVar8 = uVar10 + 2;
  if (uVar11 < uVar8) {
    uVar7 = 0;
    uVar8 = uVar10;
    if ((long)local_280 < 0) goto LAB_1000615a4;
LAB_10006157c:
    local_290 = (undefined1 *)((ulong)local_290 & 0xffffffffffffff00);
    local_280 = local_280 & 0xffffffffffffff;
  }
  else {
    uVar7 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar8;
    if (-1 < (long)local_280) goto LAB_10006157c;
LAB_1000615a4:
    *local_290 = 0;
    local_288 = 0;
    uVar8 = *(ulong *)(param_1 + 0x18);
    uVar11 = *(ulong *)(param_1 + 0x28);
  }
  if ((uVar7 != 0) && (uVar10 = (ulong)uVar7, uVar9 = uVar7, uVar10 <= uVar11 - uVar8)) {
    if ((long)local_280 < 0) {
      *local_290 = 0;
      local_288 = 0;
    }
    else {
      local_290 = (undefined1 *)((ulong)local_290 & 0xffffffffffffff00);
      local_280 = local_280 & 0xffffffffffffff;
    }
    pvVar4 = operator_new__(uVar10);
    uVar11 = *(long *)(param_1 + 0x18) + uVar10;
    if (uVar11 <= *(ulong *)(param_1 + 0x28)) {
      _memcpy(pvVar4,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar10);
      *(ulong *)(param_1 + 0x18) = uVar11;
    }
    std::string::append((char *)&local_290,(ulong)pvVar4);
    operator_delete__(pvVar4);
    uVar8 = *(ulong *)(param_1 + 0x18);
    uVar11 = *(ulong *)(param_1 + 0x28);
  }
  if (uVar8 + 4 <= uVar11) {
    uVar9 = *(uint *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar8 + 4;
  }
  puVar1 = PTR_s_instance_100f7db78;
  if (*(long *)PTR_s_instance_100f7db78 == 0) goto LAB_1000617f4;
  this_00 = *(DlgSummon **)(*(long *)PTR_s_instance_100f7db78 + 0x528);
  if (this_00 != (DlgSummon *)0x0) {
    DlgSummon::SummonReceiveResp(this_00,unaff_x20);
  }
  puVar2 = PTR_s_instance_100f7dbe0;
  lVar5 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar5 == 0) goto LAB_1000617f4;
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
  if (*(ulonglong *)(lVar5 + 8) != unaff_x23) {
    if ((*(ulonglong *)(lVar5 + 8) == unaff_x20) && (uVar9 != 0)) {
      if (uVar9 == 0xa017) {
        pcVar6 = (char *)CStringManager::GetString(0x5eb);
      }
      else {
        pcVar6 = (char *)CStringManager::GetString(0x5f2);
      }
      _snprintf((char *)&local_260,0x200,pcVar6);
      IGM::ReceiveMsg(*(undefined8 *)puVar1,9,0,"",0,"",&local_260,"",0xffffffff);
    }
    goto LAB_1000617f4;
  }
  if (uVar9 == 0) goto LAB_1000617f4;
  if (uVar9 == 0xa003) {
    ObjectMgr::GetHero(*(ObjectMgr **)puVar2);
    iVar3 = 0x5f1;
LAB_10006179c:
    pcVar6 = (char *)CStringManager::GetString(iVar3);
  }
  else {
    if (uVar9 != 0xa017) {
      ObjectMgr::GetHero(*(ObjectMgr **)puVar2);
      iVar3 = 0x5f2;
      goto LAB_10006179c;
    }
    CStringManager::GetString(0x5ea);
    _snprintf((char *)&local_260,0x200,"%s");
    ObjectMgr::GetHero(*(ObjectMgr **)puVar2);
    pcVar6 = (char *)&local_260;
  }
  Hero::ReportError(pcVar6,0);
LAB_1000617f4:
  if ((long)local_280 < 0) {
    operator_delete(local_290);
  }
  if (local_268 < 0) {
    operator_delete(local_278);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_58) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
