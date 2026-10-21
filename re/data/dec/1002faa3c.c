// ==== ConfirmPreset @ 1002faa3c ====

/* WARNING: Removing unreachable block (ram,0x0001002fad18) */
/* WARNING: Removing unreachable block (ram,0x0001002fadb0) */
/* WARNING: Restarted to delay deadcode elimination for space: stack */
/* DlgTalent::ConfirmPreset(int) */

void __thiscall DlgTalent::ConfirmPreset(DlgTalent *this,int param_1)

{
  ulong uVar1;
  ulong uVar2;
  size_t sVar3;
  ulong uVar4;
  string *psVar5;
  ulong uVar6;
  uint uVar7;
  undefined1 uVar8;
  int iVar9;
  char *pcVar10;
  undefined8 ****ppppuVar11;
  ulong *puVar12;
  undefined8 *puVar13;
  long lVar14;
  long lVar15;
  DlgMsgBox *this_00;
  undefined8 ***local_198;
  ulong uStack_190;
  undefined8 local_188;
  void *local_180;
  undefined7 uStack_178;
  undefined1 local_171;
  undefined7 uStack_170;
  undefined2 local_169;
  undefined8 local_151;
  undefined8 local_149;
  undefined8 uStack_141;
  undefined2 local_139;
  undefined8 *local_130;
  undefined1 *local_128;
  undefined4 local_120;
  undefined1 local_11c;
  undefined7 local_118;
  undefined1 uStack_111;
  undefined1 uStack_110;
  undefined2 uStack_10f;
  undefined1 local_108;
  undefined2 local_f1;
  undefined2 local_d9;
  undefined4 local_d4;
  undefined1 local_d0;
  undefined8 local_cc;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined1 local_bc;
  undefined8 local_b8;
  undefined4 uStack_b0;
  int iStack_ac;
  uint local_a8;
  string *local_a0;
  size_t sStack_98;
  ulong local_90;
  undefined7 local_88;
  undefined1 uStack_81;
  undefined7 uStack_80;
  long local_78;
  
  local_78 = *(long *)PTR____stack_chk_guard_100f7c500;
  EndPresetInput(this);
  lVar15 = *(long *)PTR_s_instance_100f7da70;
  if ((((((*(char *)(lVar15 + 0x42c) == '\x01') && ((*(byte *)(lVar15 + 0x428) & 1) == 0)) &&
        (uVar7 = *(uint *)(this + (long)param_1 * 4 + 0x3d0), -1 < (int)uVar7)) &&
       ((lVar14 = lVar15 + (ulong)uVar7 * 0x28, *(char *)(lVar14 + 0x488) == '\x01' &&
        (pcVar10 = (char *)CStringManager::GetString("UI_TALENT_PRESET_CONFIRM"),
        pcVar10 != (char *)0x0)))) &&
      ((*pcVar10 != '\0' &&
       ((iVar9 = _strcmp(pcVar10,"ID ERR!!"), iVar9 != 0 &&
        (iVar9 = _strcmp(pcVar10,"DB ERR!!"), iVar9 != 0)))))) &&
     ((iVar9 = _strcmp(pcVar10,"ERR!!"), iVar9 != 0 &&
      (this_00 = *(DlgMsgBox **)(*(long *)PTR_s_instance_100f7db78 + 0x3d0),
      this_00 != (DlgMsgBox *)0x0)))) {
    local_a0 = (string *)0x0;
    sStack_98 = 0;
    local_90 = 0;
    local_b8 = *(undefined8 *)(lVar15 + 0x400);
    uStack_b0 = *(undefined4 *)(lVar15 + 0x41c);
    iStack_ac = *(int *)(this + 0x2e8) + 1;
    *(int *)(this + 0x2e8) = iStack_ac;
    local_a8 = uVar7;
    std::string::operator=((string *)&local_a0,(string *)(lVar14 + 0x490));
    uVar6 = local_90;
    psVar5 = local_a0;
    local_169 = 0;
    local_180 = (void *)((ulong)local_180 & 0xffffffffffffff00);
    local_130 = (undefined8 *)0x0;
    local_151 = 0;
    local_139 = 0;
    uStack_141 = 0;
    local_149 = 0;
    local_128 = &DAT_200000002;
    local_120 = 0;
    local_11c = 0;
    local_f1 = 0;
    local_108 = 0;
    local_d9 = 0;
    local_d4 = 0;
    local_d0 = 0;
    local_118 = 0;
    uStack_111 = 0;
    uStack_110 = 0;
    uStack_10f = 0;
    local_cc = DAT_100d095b0;
    sVar3 = sStack_98;
    if (-1 < (long)local_90) {
      sVar3 = local_90 >> 0x38;
    }
    local_c4 = DAT_100feda00;
    local_c0 = DAT_100feda00;
    uVar1 = sVar3 + 1;
    local_bc = 0;
    if (0x7ffffffffffffff6 < uVar1) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (uVar1 < 0x17) {
      local_188 = CONCAT17((char)uVar1,(undefined7)local_188);
      ppppuVar11 = &local_198;
    }
    else {
      uVar2 = (uVar1 & 0x7ffffffffffffff8) + 8;
      uVar4 = 0x19;
      if (uVar2 != 0x18) {
        uVar4 = uVar2;
      }
      ppppuVar11 = operator_new(uVar4);
      local_188 = uVar4 | 0x8000000000000000;
      local_198 = ppppuVar11;
      uStack_190 = uVar1;
    }
    if (-1 < (long)uVar6) {
      psVar5 = (string *)&local_a0;
    }
    _memmove(ppppuVar11,psVar5,sVar3);
    *(undefined2 *)((long)ppppuVar11 + sVar3) = 10;
    puVar12 = (ulong *)std::string::append((char *)&local_198);
    uVar6 = *puVar12;
    local_88 = (undefined7)puVar12[1];
    uStack_81 = (undefined1)*(undefined8 *)((long)puVar12 + 0xf);
    uStack_80 = (undefined7)((ulong)*(undefined8 *)((long)puVar12 + 0xf) >> 8);
    uVar8 = *(undefined1 *)((long)puVar12 + 0x17);
    puVar12[1] = 0;
    puVar12[2] = 0;
    *puVar12 = 0;
    if ((char)local_169 < '\0') {
      operator_delete(local_180);
    }
    uStack_178 = local_88;
    local_171 = uStack_81;
    uStack_170 = uStack_80;
    local_169 = CONCAT11(local_169._1_1_,uVar8);
    local_180 = (void *)uVar6;
    if ((long)local_188 < 0) {
      operator_delete(local_198);
    }
    local_11c = 0;
    local_128 = (undefined1 *)CONCAT44(local_128._4_4_,6);
    uStack_110 = 1;
    puVar13 = operator_new(0x50);
    uVar6 = local_90;
    psVar5 = local_a0;
    *puVar13 = &PTR_FUN_100e8ca48;
    puVar13[1] = ApplyPreset;
    puVar13[2] = 0;
    puVar13[3] = this;
    puVar13[5] = CONCAT44(iStack_ac,uStack_b0);
    puVar13[4] = local_b8;
    *(uint *)(puVar13 + 6) = local_a8;
    if ((long)local_90 < 0) {
      FUN_10000f614(puVar13 + 7,local_a0,sStack_98);
      local_130 = puVar13;
      if ((long)uVar6 < 0) {
        operator_delete(psVar5);
      }
    }
    else {
      puVar13[8] = sStack_98;
      puVar13[7] = local_a0;
      puVar13[9] = local_90;
      local_130 = puVar13;
    }
    DlgMsgBox::ShowMsg(this_00,(tag_MsgItem *)&local_180,false);
    DlgMsgBox::tag_MsgItem::~tag_MsgItem((tag_MsgItem *)&local_180);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_78) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
