// ==== SetOperation @ 1003072e8 ====

/* DlgTeam::SetOperation(int) */

void __thiscall DlgTeam::SetOperation(DlgTeam *this,int param_1)

{
  undefined *puVar1;
  undefined8 uVar2;
  character *pcVar3;
  undefined8 in_x6;
  undefined8 in_x7;
  long lVar4;
  undefined8 *puVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  char acStack_148 [256];
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  if ((*(int *)(this + 0x2f8) == param_1) && (*(char *)(*(long *)(this + 0x260) + 0x103) == '\x01'))
  {
    *(undefined1 *)(*(long *)(this + 0x260) + 0x103) = 0;
  }
  else {
    *(int *)(this + 0x2f8) = param_1;
    (**(code **)(*(long *)this + 0x88))(this,1,1);
    pcVar3 = *(character **)(this + 0x260);
    pcVar3[0x103] = (character)0x1;
    puVar1 = PTR_s_instance_100f7db78;
    if (param_1 == 3) {
      puVar5 = *(undefined8 **)(this + 0x2f0);
      RenderFX::GotoFrame(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),pcVar3,1,false);
      uVar6 = 1;
      _sprintf(acStack_148,"text%d");
      uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),acStack_148,
                             *(character **)(this + 0x260));
      BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar1 + 8),uVar2,*puVar5,0,0,0,in_x6,in_x7,uVar6);
      uVar6 = 2;
      _sprintf(acStack_148,"text%d");
      uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),acStack_148,
                             *(character **)(this + 0x260));
      BaseMenu::SetSWFText
                ((BaseMenu *)(*(long *)puVar1 + 8),uVar2,puVar5[1],0,0,0,in_x6,in_x7,uVar6);
      uVar6 = 3;
      _sprintf(acStack_148,"text%d");
      uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),acStack_148,
                             *(character **)(this + 0x260));
      BaseMenu::SetSWFText
                ((BaseMenu *)(*(long *)puVar1 + 8),uVar2,puVar5[2],0,0,0,in_x6,in_x7,uVar6);
      uVar7 = 4;
      _sprintf(acStack_148,"text%d");
      uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),acStack_148,
                             *(character **)(this + 0x260));
      lVar4 = *(long *)puVar1;
      uVar6 = puVar5[3];
    }
    else {
      if (param_1 == 2) {
        puVar5 = *(undefined8 **)(this + 0x2e8);
      }
      else {
        if (param_1 != 1) goto LAB_10030764c;
        puVar5 = *(undefined8 **)(this + 0x2e0);
      }
      RenderFX::GotoFrame(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),pcVar3,0,false);
      uVar6 = 1;
      _sprintf(acStack_148,"text%d");
      uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),acStack_148,
                             *(character **)(this + 0x260));
      BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar1 + 8),uVar2,*puVar5,0,0,0,in_x6,in_x7,uVar6);
      uVar6 = 2;
      _sprintf(acStack_148,"text%d");
      uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),acStack_148,
                             *(character **)(this + 0x260));
      BaseMenu::SetSWFText
                ((BaseMenu *)(*(long *)puVar1 + 8),uVar2,puVar5[1],0,0,0,in_x6,in_x7,uVar6);
      uVar6 = 3;
      _sprintf(acStack_148,"text%d");
      uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),acStack_148,
                             *(character **)(this + 0x260));
      BaseMenu::SetSWFText
                ((BaseMenu *)(*(long *)puVar1 + 8),uVar2,puVar5[2],0,0,0,in_x6,in_x7,uVar6);
      uVar6 = 4;
      _sprintf(acStack_148,"text%d");
      uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),acStack_148,
                             *(character **)(this + 0x260));
      BaseMenu::SetSWFText
                ((BaseMenu *)(*(long *)puVar1 + 8),uVar2,puVar5[3],0,0,0,in_x6,in_x7,uVar6);
      uVar7 = 5;
      _sprintf(acStack_148,"text%d");
      uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),acStack_148,
                             *(character **)(this + 0x260));
      lVar4 = *(long *)puVar1;
      uVar6 = puVar5[4];
    }
    BaseMenu::SetSWFText((BaseMenu *)(lVar4 + 8),uVar2,uVar6,0,0,0,in_x6,in_x7,uVar7);
  }
LAB_10030764c:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
