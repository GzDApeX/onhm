// ==== Init @ 100287724 ====

/* DlgPVPSetting::Init() */

void __thiscall DlgPVPSetting::Init(DlgPVPSetting *this)

{
  undefined *puVar1;
  undefined8 uVar2;
  character *pcVar3;
  
  puVar1 = PTR_s_instance_100f7db78;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),"btnClose",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 600) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtTitleArena",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x260) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtPVPTouchTip",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x268) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtTitle2V2ArenaRank",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x270) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"btn2V2Mode",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x278) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"subTxtNormal01",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x280) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txt2V2Mode",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x288) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtGame1",
                         *(character **)(this + 0x280));
  *(undefined8 *)(this + 0x290) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtWin1",
                         *(character **)(this + 0x280));
  *(undefined8 *)(this + 0x298) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtLose1",
                         *(character **)(this + 0x280));
  *(undefined8 *)(this + 0x2a0) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtRate1",
                         *(character **)(this + 0x280));
  *(undefined8 *)(this + 0x2a8) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtVaGame1",
                         *(character **)(this + 0x280));
  *(undefined8 *)(this + 0x2b0) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtVaWin1",
                         *(character **)(this + 0x280));
  *(undefined8 *)(this + 0x2b8) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtVaLose1",
                         *(character **)(this + 0x280));
  *(undefined8 *)(this + 0x2c0) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtVaRate1",
                         *(character **)(this + 0x280));
  *(undefined8 *)(this + 0x2c8) = uVar2;
  pcVar3 = (character *)
           RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"subTxtWait01",
                          *(character **)(this + 8));
  *(character **)(this + 0x2d0) = pcVar3;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtWait1",pcVar3);
  *(undefined8 *)(this + 0x2d8) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtTip1",
                         *(character **)(this + 0x2d0));
  *(undefined8 *)(this + 0x2e0) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtTitle4V4ArenaRank",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x2e8) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"btn4V4Mode",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x2f0) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"subTxtNormal02",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x2f8) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txt4V4Mode",
                         *(character **)(this + 8));
  *(undefined8 *)(this + 0x300) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtGame2",
                         *(character **)(this + 0x2f8));
  *(undefined8 *)(this + 0x308) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtWin2",
                         *(character **)(this + 0x2f8));
  *(undefined8 *)(this + 0x310) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtLose2",
                         *(character **)(this + 0x2f8));
  *(undefined8 *)(this + 0x318) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtRate2",
                         *(character **)(this + 0x2f8));
  *(undefined8 *)(this + 800) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtVaGame2",
                         *(character **)(this + 0x2f8));
  *(undefined8 *)(this + 0x328) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtVaWin2",
                         *(character **)(this + 0x2f8));
  *(undefined8 *)(this + 0x330) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtVaLose2",
                         *(character **)(this + 0x2f8));
  *(undefined8 *)(this + 0x338) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtVaRate2",
                         *(character **)(this + 0x2f8));
  *(undefined8 *)(this + 0x340) = uVar2;
  pcVar3 = (character *)
           RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"subTxtWait02",
                          *(character **)(this + 8));
  *(character **)(this + 0x348) = pcVar3;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtWait2",pcVar3);
  *(undefined8 *)(this + 0x350) = uVar2;
  uVar2 = RenderFX::Find(*(RenderFX **)(*(long *)puVar1 + 0x28),"txtTip2",
                         *(character **)(this + 0x348));
  *(undefined8 *)(this + 0x358) = uVar2;
  (**(code **)(*(long *)this + 0xd0))(this);
  ClearArenaPlayerDisplay(this);
  InitArenaBtnState(this);
  *(undefined1 *)(*(long *)(this + 8) + 0x103) = 0;
  return;
}
