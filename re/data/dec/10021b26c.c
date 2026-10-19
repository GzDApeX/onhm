// ==== PopupMenuCallback @ 10021b26c ====

/* DlgFriendList::PopupMenuCallback(void*) */

void DlgFriendList::PopupMenuCallback(void *param_1)

{
  long lVar1;
  
  lVar1 = *(long *)((long)param_1 + 0x2f0);
  *(undefined1 *)(*(long *)(lVar1 + 0x18) + 0x103) = 0;
  *(undefined1 *)(*(long *)(lVar1 + 0x40) + 0x103) = 0;
  *(undefined1 *)(*(long *)(lVar1 + 0x68) + 0x103) = 0;
  *(undefined1 *)(*(long *)(lVar1 + 0x90) + 0x103) = 0;
  *(undefined1 *)(*(long *)(lVar1 + 0xb8) + 0x103) = 0;
  *(undefined1 *)(*(long *)(lVar1 + 0xe0) + 0x103) = 0;
  *(undefined1 *)(*(long *)(lVar1 + 0x108) + 0x103) = 0;
  *(undefined1 *)(*(long *)(lVar1 + 0x130) + 0x103) = 0;
  return;
}
