// ==== HandleChatGetPlayerInfo @ 1001f6bdc ====

/* DlgChatPlayerInfo::HandleChatGetPlayerInfo(INetPacket&) */

void __thiscall
DlgChatPlayerInfo::HandleChatGetPlayerInfo(DlgChatPlayerInfo *this,INetPacket *param_1)

{
  ulong uVar1;
  char *pcVar2;
  void *pvVar3;
  undefined8 in_x6;
  undefined8 in_x7;
  ulong uVar4;
  long lVar5;
  ulong uVar6;
  ulong uVar7;
  uint uVar8;
  char *pcVar9;
  char local_2a0;
  undefined7 uStack_29f;
  char local_289;
  char local_288;
  undefined7 uStack_287;
  char local_271;
  undefined8 local_270;
  undefined8 uStack_268;
  undefined8 uStack_260;
  undefined8 uStack_258;
  undefined8 local_250;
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
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  this[0x288] = (DlgChatPlayerInfo)0x0;
  local_289 = 0;
  local_2a0 = '\0';
  uVar4 = *(ulong *)(param_1 + 0x18);
  uVar6 = uVar4 + 2;
  uVar7 = *(ulong *)(param_1 + 0x28);
  if (uVar7 < uVar6) {
    local_288 = '\0';
    local_271 = '\0';
    uVar6 = uVar4;
  }
  else {
    uVar4 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar6;
    local_288 = '\0';
    local_271 = '\0';
    if ((uVar4 != 0) && (uVar4 <= uVar7 - uVar6)) {
      pvVar3 = operator_new__(uVar4);
      if (uVar6 + uVar4 <= uVar7) {
        _memcpy(pvVar3,(void *)(*(long *)(param_1 + 0x10) + uVar6),uVar4);
        *(ulong *)(param_1 + 0x18) = uVar6 + uVar4;
      }
      std::string::append(&local_288,(ulong)pvVar3);
      operator_delete__(pvVar3);
      uVar6 = *(ulong *)(param_1 + 0x18);
      uVar7 = *(ulong *)(param_1 + 0x28);
    }
  }
  uVar4 = uVar6 + 1;
  if (uVar4 <= uVar7) {
    this[0x288] = *(DlgChatPlayerInfo *)(*(long *)(param_1 + 0x10) + uVar6);
    lVar5 = *(long *)(param_1 + 0x18);
    uVar6 = lVar5 + 1;
    *(ulong *)(param_1 + 0x18) = uVar6;
    uVar7 = *(ulong *)(param_1 + 0x28);
    uVar4 = lVar5 + 2;
  }
  if (uVar7 < uVar4) {
    uVar8 = 0;
    uVar1 = uVar4;
  }
  else {
    uVar8 = (uint)*(byte *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar1 = uVar4 + 1;
    uVar6 = uVar4;
  }
  if (uVar7 < uVar1) {
    uVar4 = 0;
  }
  else {
    uVar4 = (ulong)*(byte *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar6 = uVar1;
  }
  uVar1 = uVar6 + 2;
  if (uVar7 < uVar1) {
    local_2a0 = '\0';
    local_289 = '\0';
  }
  else {
    uVar6 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar1;
    local_2a0 = '\0';
    local_289 = '\0';
    if ((uVar6 != 0) && (uVar6 <= uVar7 - uVar1)) {
      pvVar3 = operator_new__(uVar6);
      if (uVar1 + uVar6 <= uVar7) {
        _memcpy(pvVar3,(void *)(*(long *)(param_1 + 0x10) + uVar1),uVar6);
        *(ulong *)(param_1 + 0x18) = uVar1 + uVar6;
      }
      std::string::append(&local_2a0,(ulong)pvVar3);
      operator_delete__(pvVar3);
    }
  }
  pcVar2 = (char *)CONCAT71(uStack_287,local_288);
  if (-1 < local_271) {
    pcVar2 = &local_288;
  }
  BaseMenu::SetSWFText(*(BaseMenu **)(this + 0x60),*(undefined8 *)(this + 0x260),pcVar2,0,0,0);
  uVar8 = uVar8 + (uint)(byte)this[0x288] * 2;
  if (((uVar8 - 2 < 8) && (*(long *)(this + 0x268) != 0)) &&
     (*(long *)(this + (ulong)uVar8 * 8 + 0x290) != 0)) {
    BaseMenu::SetSWFText
              (*(BaseMenu **)(this + 0x60),*(long *)(this + 0x268),
               *(long *)(this + (ulong)uVar8 * 8 + 0x290),0,0,0);
  }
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
  local_250 = 0;
  uStack_238 = 0;
  uStack_240 = 0;
  uStack_268 = 0;
  local_270 = 0;
  uStack_258 = 0;
  uStack_260 = 0;
  pcVar9 = "Level";
  _snprintf((char *)&local_270,0x200,"%s:%d");
  BaseMenu::SetSWFText
            (*(BaseMenu **)(this + 0x60),*(undefined8 *)(this + 0x270),&local_270,0,0,0,in_x6,in_x7,
             pcVar9,uVar4);
  pcVar2 = (char *)CONCAT71(uStack_29f,local_2a0);
  if (-1 < local_289) {
    pcVar2 = &local_2a0;
  }
  BaseMenu::SetSWFText
            (*(BaseMenu **)(this + 0x60),*(undefined8 *)(this + 0x278),pcVar2,0,0,0,in_x6,in_x7,
             pcVar9,uVar4);
  (**(code **)(*(long *)this + 0x88))(this,1,1);
  if (local_289 < '\0') {
    operator_delete((void *)CONCAT71(uStack_29f,local_2a0));
  }
  if (local_271 < '\0') {
    operator_delete((void *)CONCAT71(uStack_287,local_288));
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_68) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
