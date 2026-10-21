// ==== HandleSOSCooldown @ 100060670 ====

/* CGameSession::HandleSOSCooldown(INetPacket&) */

void __thiscall CGameSession::HandleSOSCooldown(CGameSession *this,INetPacket *param_1)

{
  if (*(long *)(this + 0x5c0) != 0) {
    if (*(long *)(param_1 + 0x18) + 4U <= *(ulong *)(param_1 + 0x28)) {
      *(undefined4 *)(*(long *)(this + 0x5c0) + 0x89e0) =
           *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
      *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
    }
    PopupMenuOption::CoolDownSOSButton
              (*(PopupMenuOption **)(*(long *)PTR_s_instance_100f7db78 + 0x428),true);
    return;
  }
  return;
}
