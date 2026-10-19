// ==== OnWebRequestEvent @ 10007c7ec ====

/* WebSession::OnWebRequestEvent(XPlayerLib::EventDispatcher&, XPlayerLib::GLXEvent&) */

void __thiscall
WebSession::OnWebRequestEvent(WebSession *this,EventDispatcher *param_1,GLXEvent *param_2)

{
  EventDispatcher *pEVar1;
  code *pcVar2;
  uint uVar3;
  long lVar4;
  
  if (*(long *)(this + 0x48) != 0) {
    lVar4 = *(long *)(this + 0x40);
    uVar3 = *(uint *)(lVar4 + 0x10);
    if (uVar3 == 0x13) {
      if (((*(int *)(lVar4 + 0x78) != 0) &&
          (pEVar1 = *(EventDispatcher **)(this + 0x10),
          param_1 == pEVar1 && *(int *)(lVar4 + 0x78) == *(int *)(this + 800))) &&
         (((byte)this[0x30c] & 1) == 0)) {
joined_r0x00010007c8c4:
        if (pEVar1 != (EventDispatcher *)0x0) {
          (**(code **)(*(long *)pEVar1 + 0xe8))(pEVar1,this + 0x18,this + 0x30);
          uVar3 = *(uint *)(lVar4 + 0x10);
        }
        pcVar2 = *(code **)(this + (long)(int)uVar3 * 0x10 + 0x50);
        if ((*(ulong *)(this + (long)(int)uVar3 * 0x10 + 0x58) & 1) != 0) {
          pcVar2 = *(code **)(*(long *)(this + ((long)*(ulong *)(this + (long)(int)uVar3 * 0x10 +
                                                                        0x58) >> 1)) +
                             ((ulong)pcVar2 & 0xffffffff));
        }
        (*pcVar2)(this + ((long)*(ulong *)(this + (long)(int)uVar3 * 0x10 + 0x58) >> 1),param_1,
                  param_2);
        DoNextAction(this,false);
        return;
      }
    }
    else if (uVar3 < 0x15) {
      pEVar1 = *(EventDispatcher **)(this + 0x10);
      goto joined_r0x00010007c8c4;
    }
  }
  return;
}
