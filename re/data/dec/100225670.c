// ==== Init @ 100225670 ====

/* DlgGuildCreate::Init() */

void __thiscall DlgGuildCreate::Init(DlgGuildCreate *this)

{
  bool bVar1;
  character *pcVar2;
  undefined8 uVar3;
  char *pcVar4;
  long lVar5;
  BaseMenu *pBVar6;
  undefined8 uVar7;
  character *pcVar8;
  DlgGuildCreate *pDVar9;
  DlgGuildCreate *pDVar10;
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
  undefined8 local_120;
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
  undefined8 local_60;
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  pDVar9 = this + 0x60;
  pDVar10 = this + 8;
  pcVar2 = (character *)
           RenderFX::Find(*(RenderFX **)(*(long *)pDVar9 + 0x20),"btnconfirm",*(character **)pDVar10
                         );
  uVar3 = DlgBase::PushControllerItem((DlgBase *)this,pcVar2,false,1);
  *(undefined8 *)(this + 600) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)pDVar9 + 0x20),"info",*(character **)pDVar10);
  *(undefined8 *)(this + 0x260) = uVar3;
  uVar3 = RenderFX::Find(*(RenderFX **)(*(long *)pDVar9 + 0x20),"btnclose",*(character **)pDVar10);
  *(undefined8 *)(this + 0x268) = uVar3;
  *(undefined8 *)(this + 0x148) = uVar3;
  pBVar6 = *(BaseMenu **)pDVar9;
  uVar7 = *(undefined8 *)(this + 0x260);
  uVar3 = CStringManager::GetString(0x344);
  BaseMenu::SetSWFText(pBVar6,uVar7,uVar3,0,0,0);
  uStack_68 = 0;
  local_60 = 0;
  pcVar2 = *(character **)pDVar9;
  pcVar8 = *(character **)(this + 600);
  pcVar4 = (char *)RenderFX::Find(*(RenderFX **)(pcVar2 + 0x20),"textconfirm",*(character **)pDVar10
                                 );
  bVar1 = (bool)CStringManager::GetString(0x345);
  ButtonUnit::Init((BaseMenu *)&local_110,pcVar2,pcVar8,pcVar4,bVar1);
  uStack_148 = uStack_88;
  local_150 = local_90;
  uStack_138 = uStack_78;
  uStack_140 = uStack_80;
  uStack_128 = uStack_68;
  local_130 = local_70;
  local_120 = local_60;
  uStack_188 = uStack_c8;
  local_190 = local_d0;
  uStack_178 = uStack_b8;
  uStack_180 = uStack_c0;
  uStack_168 = uStack_a8;
  local_170 = local_b0;
  uStack_158 = uStack_98;
  uStack_160 = uStack_a0;
  uStack_1c8 = uStack_108;
  local_1d0 = local_110;
  uStack_1b8 = uStack_f8;
  uStack_1c0 = uStack_100;
  uStack_1a8 = uStack_e8;
  local_1b0 = local_f0;
  uStack_198 = uStack_d8;
  uStack_1a0 = uStack_e0;
  ButtonUnitGroup::AddButton((ButtonUnitGroup *)(this + 0x230),&local_1d0);
  pBVar6 = *(BaseMenu **)pDVar9;
  pcVar2 = (character *)
           RenderFX::Find(*(RenderFX **)(pBVar6 + 0x20),"btninputname",*(character **)pDVar10);
  pcVar2 = (character *)DlgBase::PushControllerItem((DlgBase *)this,pcVar2,false,1);
  Guild_UI::gud_TextEditButton::Init
            ((gud_TextEditButton *)(this + 0x270),pBVar6,pcVar2,false,false,1);
  Guild_UI::gud_TextEditButton::SetText((gud_TextEditButton *)(this + 0x270),"",DAT_100fe7ab0);
  lVar5 = *(long *)(this + 0x2a8);
  *(undefined4 *)(lVar5 + 0x1c) = 0x10;
  *(undefined1 *)(lVar5 + 0x20) = 0;
  *(undefined4 *)(this + 0x2d0) = 1;
  (**(code **)(*(long *)this + 0x88))(this,0,1);
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
