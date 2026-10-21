// ==== MsgBoxCallback @ 10032ecec ====

/* CGemCombined::MsgBoxCallback(void*) */

void CGemCombined::MsgBoxCallback(void *param_1)

{
  long lVar1;
  character *pcVar2;
  
  lVar1 = _GetItemInBag(param_1,*(int *)((long)param_1 + 0x1b8));
  if (lVar1 == 0) {
    _Reset(param_1);
    return;
  }
  if (*(int *)((long)param_1 + 0x1d4) == 1) {
    *(undefined8 *)((long)param_1 + 0x1d4) = 0x7d000000002;
    if (*(long *)((long)param_1 + 0xf0) != 0) {
      *(undefined1 *)(*(long *)((long)param_1 + 0xf0) + 0x103) = 0;
    }
    if (*(long *)((long)param_1 + 0x128) != 0) {
      *(undefined1 *)(*(long *)((long)param_1 + 0x128) + 0x103) = 0;
    }
    if (*(long *)((long)param_1 + 0x160) != 0) {
      *(undefined1 *)(*(long *)((long)param_1 + 0x160) + 0x103) = 0;
    }
    pcVar2 = *(character **)((long)param_1 + 0x40);
    pcVar2[0x103] = (character)0x1;
    *(undefined1 *)(*(long *)((long)param_1 + 0xa0) + 0x103) = 0;
    *(undefined1 *)(*(long *)((long)param_1 + 0xb8) + 0x103) = 0;
    RenderFX::GotoFrame(*(RenderFX **)(*(long *)PTR_s_instance_100f7db78 + 0x28),pcVar2,0,true);
    return;
  }
  return;
}
