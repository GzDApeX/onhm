// ==== SendCastSpellToItem @ 100113938 ====

/* SendCastSpellToItem(void*, void*, void*, void*) */

void SendCastSpellToItem(void *param_1,void *param_2,void *param_3,void *param_4)

{
  if ((param_2 != (void *)0x0) && (param_3 != (void *)0x0)) {
    Hero::CastSpellToItem(param_3,(uint)param_1,param_2);
    return;
  }
  return;
}
