// ==== Update @ 10031c6d8 ====

/* DlgUpdateData::Update(int) */

void DlgUpdateData::Update(int param_1)

{
  undefined *puVar1;
  ulong uVar2;
  undefined8 in_x6;
  undefined8 in_x7;
  ulong uVar3;
  ulong uVar4;
  float fVar5;
  char acStack_58 [32];
  long local_38;
  
  puVar1 = PTR_s_instance_100f7db80;
  uVar2 = (ulong)(uint)param_1;
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (*(uint *)(uVar2 + 0x340) == 0) {
    uVar3 = 0;
  }
  else {
    fVar5 = (float)NEON_ucvtf(*(undefined4 *)(uVar2 + 0x344));
    uVar3 = (ulong)(uint)(int)((fVar5 / (float)*(uint *)(uVar2 + 0x340)) * 100.0);
  }
  RenderFX::GotoFrame(*(RenderFX **)(*(long *)PTR_s_instance_100f7db80 + 0x28),
                      *(character **)(uVar2 + 0x338),
                      0x32 - (int)(((float)(int)uVar3 / 100.0) * 50.0),false);
  _sprintf(acStack_58,"%d %%");
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)puVar1 + 8),*(undefined8 *)(uVar2 + 0x330),acStack_58,0,0,0,in_x6
             ,in_x7,uVar3);
  uVar3 = (ulong)*(uint *)(uVar2 + 0x344);
  uVar4 = (ulong)*(uint *)(uVar2 + 0x340);
  _sprintf(acStack_58," %d / %d");
  BaseMenu::SetSWFText
            ((BaseMenu *)(*(long *)puVar1 + 8),*(undefined8 *)(uVar2 + 0x328),acStack_58,0,0,0,in_x6
             ,in_x7,uVar3,uVar4);
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ==== Show @ 10031bc2c ====

/* DlgUpdateData::Show(bool, bool) */

void __thiscall DlgUpdateData::Show(DlgUpdateData *this,bool param_1,bool param_2)

{
  DlgBase::Show((DlgBase *)this,param_1,param_2);
  if (param_1) {
    return;
  }
  RenderFX::GotoFrame(*(RenderFX **)(*(long *)PTR_s_instance_100f7db80 + 0x28),
                      *(character **)(this + 0x338),0x32,false);
  return;
}



// ==== Init @ 10031ba0c ====

/* DlgUpdateData::Init() */

void __thiscall DlgUpdateData::Init(DlgUpdateData *this)

{
  undefined *puVar1;
  bool bVar2;
  character *pcVar3;
  undefined8 uVar4;
  char *pcVar5;
  character *pcVar6;
  
  puVar1 = PTR_s_instance_100f7db80;
  pcVar3 = (character *)
           RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db80 + 0x28),
                          "LGM.dlgupdatedata");
  *(character **)(this + 8) = pcVar3;
  pcVar3[0x103] = (character)0x0;
  uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"btncancel",pcVar3);
  *(undefined8 *)(this + 600) = uVar4;
  pcVar5 = (char *)RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtcancel",
                                  *(character **)(this + 8));
  *(char **)(this + 0x260) = pcVar5;
  pcVar6 = *(character **)(this + 600);
  pcVar6[0x103] = (character)0x0;
  pcVar5[0x103] = '\0';
  pcVar3 = (character *)0x0;
  if (*(long *)puVar1 != 0) {
    pcVar3 = (character *)(*(long *)puVar1 + 8);
  }
  bVar2 = (bool)CStringManager::GetString(4);
  ButtonUnit::Init((BaseMenu *)(this + 0x268),pcVar3,pcVar6,pcVar5,bVar2);
  uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"title",*(character **)(this + 8));
  *(undefined8 *)(this + 800) = uVar4;
  uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtdatacapacity",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x328) = uVar4;
  uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtprocess",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x330) = uVar4;
  uVar4 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"animprocess",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x338) = uVar4;
  BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar1 + 8),*(undefined8 *)(this + 0x328),"",0,0,0);
  BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar1 + 8),*(undefined8 *)(this + 0x330),"",0,0,0);
  RenderFX::GotoFrame(*(RenderFX **)(*(long *)puVar1 + 0x28),*(character **)(this + 0x338),0x32,
                      false);
                    /* WARNING: Could not recover jumptable at 0x00010031bbb0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(long *)this + 0xd0))(this);
  return;
}



