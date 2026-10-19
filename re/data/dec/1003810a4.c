// ==== QueryReturned @ 1003810a4 ====

/* CPageBid::QueryReturned(int, int) */

void __thiscall CPageBid::QueryReturned(CPageBid *this,int param_1,int param_2)

{
  char *pcVar1;
  
  if ((param_2 == 0 && param_1 == 0) && (*(int *)(this + 0x1198) == 2)) {
    ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    pcVar1 = (char *)CStringManager::GetString(0x5dc);
    Hero::ReportError(pcVar1,0);
  }
  *(undefined4 *)(this + 0x1198) = 0;
  return;
}
