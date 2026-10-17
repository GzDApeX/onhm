// ==== DiscardItem @ 10023e7e8 ====

/* DiscardItem(void*) */

void DiscardItem(void *param_1)

{
  CGameSession::SendDestoryItem
            (*(CGameSession **)PTR_s_instance_100f7da70,*(ulonglong *)((long)param_1 + 8),
             *(int *)((long)param_1 + 0x20),*(uint *)(*(long *)((long)param_1 + 0x18) + 0xc));
  return;
}







