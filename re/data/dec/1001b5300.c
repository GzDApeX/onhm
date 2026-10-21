// ==== LoadDataFromPacket @ 1001b5300 ====

/* DlgActivity::LoadDataFromPacket(INetPacket&) */

void __thiscall DlgActivity::LoadDataFromPacket(DlgActivity *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined *puVar2;
  undefined8 uVar3;
  char *pcVar4;
  ulong uVar5;
  undefined4 uVar6;
  long in_x11;
  undefined8 uVar7;
  ulong unaff_x22;
  long lVar8;
  
  uVar5 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar5 + 2;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    in_x11 = *(long *)(param_1 + 0x10);
    unaff_x22 = (ulong)*(ushort *)(in_x11 + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar5 = uVar1;
  }
  uVar6 = (undefined4)in_x11;
  if (uVar5 + 4 <= *(ulong *)(param_1 + 0x28)) {
    uVar6 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar5 + 4;
  }
  *(undefined4 *)(this + 0x2b4) = uVar6;
  uVar3 = gameswf::tu_timer::get_systime();
  *(undefined8 *)(this + 0x2b8) = uVar3;
  this[0x2c0] = (DlgActivity)0x0;
  puVar2 = PTR_s_instance_100f7db78;
  lVar8 = *(long *)PTR_s_instance_100f7db78;
  uVar7 = *(undefined8 *)(this + 0x2d0);
  uVar3 = DlgLeaderBoard::GetLBThemeName((ushort)unaff_x22);
  BaseMenu::SetSWFText((BaseMenu *)(lVar8 + 8),uVar7,uVar3,0,0,0);
  lVar8 = *(long *)puVar2;
  uVar3 = *(undefined8 *)(this + 0x270);
  pcVar4 = "";
  if ((((uint)unaff_x22 & 0xffff) < 9) && ((0x17fU >> (ulong)((uint)unaff_x22 & 0x1f) & 1) != 0)) {
    pcVar4 = (char *)CStringManager::GetString(*(int *)(&DAT_100d11f28 + (unaff_x22 & 0xffff) * 4));
  }
  BaseMenu::SetSWFText((BaseMenu *)(lVar8 + 8),uVar3,pcVar4,0,0,0);
  return;
}
