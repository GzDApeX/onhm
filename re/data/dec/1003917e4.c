// ==== Update @ 1003917e4 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CRandDungeon::Update(int) */

void __thiscall CRandDungeon::Update(CRandDungeon *this,int param_1)

{
  int iVar1;
  undefined *puVar2;
  DlgMsgBox *this_00;
  char *pcVar3;
  undefined8 in_x6;
  undefined8 in_x7;
  long lVar4;
  ulong uVar5;
  undefined1 local_170;
  undefined7 uStack_16f;
  char local_159;
  char local_158;
  undefined7 uStack_157;
  char local_141;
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
  undefined8 local_60;
  undefined8 uStack_58;
  undefined8 uStack_50;
  undefined8 uStack_48;
  long local_38;
  
  puVar2 = PTR_s_instance_100f7db78;
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar4 = *(long *)PTR_s_instance_100f7db78;
  if (lVar4 != 0) {
    local_141 = '\0';
    local_158 = '\0';
    local_159 = '\0';
    local_170 = 0;
    if (-1 < *(int *)(this + 0x18)) {
      *(int *)(this + 0x18) = *(int *)(this + 0x18) + param_1;
    }
    if (-1 < *(int *)(this + 0x1c)) {
      iVar1 = *(int *)(this + 0x1c) + param_1;
      *(int *)(this + 0x1c) = iVar1;
      if (iVar1 < 30000) {
        uStack_58 = 0;
        local_60 = 0;
        uStack_48 = 0;
        uStack_50 = 0;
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
        uVar5 = (ulong)(30000 - iVar1) / 1000;
        uStack_138 = 0;
        local_140 = 0;
        uStack_128 = 0;
        uStack_130 = 0;
        _sprintf((char *)&local_140,"%d");
        std::string::assign(&local_158);
        GetHtmlStringNew(&local_158,&local_170,0xffffffff,0,_DAT_100ff0d44,0,in_x6,in_x7,uVar5);
        pcVar3 = (char *)CStringManager::GetString(0x709);
        _sprintf((char *)&local_140,pcVar3);
        if (*(DlgMsgBox **)(*(long *)puVar2 + 0x3d0) != (DlgMsgBox *)0x0) {
          DlgMsgBox::SetCurMsgText
                    (*(DlgMsgBox **)(*(long *)puVar2 + 0x3d0),(char *)&local_140,*(long *)(this + 8)
                    );
        }
        if (local_159 < '\0') {
          operator_delete((void *)CONCAT71(uStack_16f,local_170));
        }
      }
      else {
        *(undefined4 *)(this + 0x1c) = 0xffffffff;
        this_00 = *(DlgMsgBox **)(lVar4 + 0x3d0);
        if (this_00 != (DlgMsgBox *)0x0) {
          DlgMsgBox::CancelMsg(this_00,this);
          *(undefined4 *)(this + 0x68) = 0xffffffff;
        }
        CGameSession::SendRandDungeonEnterMapConfirmResp
                  (*(CGameSession **)PTR_s_instance_100f7da70,false);
      }
    }
    if (local_141 < '\0') {
      operator_delete((void *)CONCAT71(uStack_157,local_158));
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_38) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
