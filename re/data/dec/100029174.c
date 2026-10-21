// ==== HandleGetAllLottoItemList @ 100029174 ====

/* CGameSession::HandleGetAllLottoItemList(INetPacket&) */

void __thiscall CGameSession::HandleGetAllLottoItemList(CGameSession *this,INetPacket *param_1)

{
  undefined *puVar1;
  STOREM *pSVar2;
  
  puVar1 = PTR_s_instance_100f7dba0;
  pSVar2 = *(STOREM **)PTR_s_instance_100f7dba0;
  if (pSVar2 == (STOREM *)0x0) {
    pSVar2 = operator_new(0x6f8);
    STOREM::STOREM(pSVar2);
    (**(code **)(*(long *)pSVar2 + 0x10))(pSVar2,0);
    pSVar2 = *(STOREM **)puVar1;
    if (pSVar2 == (STOREM *)0x0) {
      pSVar2 = operator_new(0x6f8);
      STOREM::STOREM(pSVar2);
      (**(code **)(*(long *)pSVar2 + 0x10))(pSVar2,0);
    }
  }
  CStoreLotto::UpdateAllLottoItemList((CStoreLotto *)(*(long *)(pSVar2 + 0x240) + 0x338),param_1);
  return;
}
