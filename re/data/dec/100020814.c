// ==== HandlePlayerAttributeRespon @ 100020814 ====

/* CGameSession::HandlePlayerAttributeRespon(INetPacket&) */

void __thiscall CGameSession::HandlePlayerAttributeRespon(CGameSession *this,INetPacket *param_1)

{
  undefined *puVar1;
  int iVar2;
  DlgCharacter *this_00;
  
  if (*(Hero **)(this + 0x5c0) != (Hero *)0x0) {
    Hero::LoadFromCharacterStatsPacket(*(Hero **)(this + 0x5c0),param_1);
    puVar1 = PTR_s_instance_100f7db78;
    if (*(DlgCharacter **)(*(long *)PTR_s_instance_100f7db78 + 0x310) != (DlgCharacter *)0x0) {
      DlgCharacter::UpdateCharacterAttributes
                (*(DlgCharacter **)(*(long *)PTR_s_instance_100f7db78 + 0x310));
    }
    IGM::UpdateHeroAccPropValue(*(IGM **)(*(long *)PTR_s_instance_100f7db88 + 0x178));
    if (((*(long *)puVar1 != 0) &&
        (this_00 = *(DlgCharacter **)(*(long *)puVar1 + 0x310), this_00 != (DlgCharacter *)0x0)) &&
       (iVar2 = DlgCharacter::IsPropertyShow(this_00), iVar2 != 0)) {
      DlgCharacter::SetCurAttr(this_00);
      return;
    }
  }
  return;
}
