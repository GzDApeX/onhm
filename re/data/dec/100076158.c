// ==== HandleUpdateServerInfo @ 100076158 ====

/* WebSession::HandleUpdateServerInfo(XPlayerLib::EventDispatcher&, XPlayerLib::GLXEvent&) */

void __thiscall
WebSession::HandleUpdateServerInfo(WebSession *this,EventDispatcher *param_1,GLXEvent *param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  GLXEvent *pGVar4;
  WebSession *pWVar5;
  WebSession *pWVar6;
  
  this[0x30d] = (WebSession)0x0;
  if (*(int *)(param_2 + 8) != 0) {
    this[0x30c] = (WebSession)0x0;
    goto LAB_100076178;
  }
  pGVar4 = param_2 + 0x38;
  if ((char)param_2[0x4f] < '\0') {
    if (*(long *)(param_2 + 0x40) != 0) {
      pGVar4 = *(GLXEvent **)pGVar4;
      goto LAB_1000761d4;
    }
  }
  else if (param_2[0x4f] != (GLXEvent)0x0) {
LAB_1000761d4:
    iVar3 = _atoi((char *)pGVar4);
    if (iVar3 != 0) {
LAB_100076178:
      *(undefined4 *)(this + 800) = 0;
      *(undefined4 *)(this + 0x318) = 0xffffffff;
      *(undefined8 *)(this + 0x328) = 0;
      uVar2 = -(*(int *)(this + 0x314) + 1U);
      uVar1 = *(int *)(this + 0x314) + 1U & 3;
      if (-1 < (int)uVar2) {
        uVar1 = -(uVar2 & 3);
      }
      *(uint *)(this + 0x314) = uVar1;
      return;
    }
  }
  pWVar6 = this + 0x508;
  if (pWVar6 == (WebSession *)(param_2 + 0x70)) goto LAB_100076248;
  if (*(long *)(this + 0x518) == 0) {
    pWVar5 = (WebSession *)FUN_100080870(pWVar6,*(undefined8 *)(param_2 + 0x78),pWVar6);
    pWVar6 = this + 0x510;
    *(WebSession **)(this + 0x510) = pWVar5;
    if (pWVar5 != (WebSession *)0x0) {
      *(WebSession **)(pWVar5 + 0x10) = pWVar6;
      goto LAB_100076230;
    }
  }
  else {
    pWVar5 = (WebSession *)
             FUN_1000806f8(pWVar6,*(undefined8 *)(this + 0x510),*(undefined8 *)(param_2 + 0x78),
                           pWVar6);
    *(WebSession **)(this + 0x510) = pWVar5;
    if (pWVar5 == (WebSession *)0x0) {
      pWVar6 = this + 0x510;
    }
    else {
LAB_100076230:
      do {
        pWVar6 = pWVar5;
        pWVar5 = *(WebSession **)pWVar6;
      } while (*(WebSession **)pWVar6 != (WebSession *)0x0);
    }
  }
  *(WebSession **)(this + 0x508) = pWVar6;
  *(undefined8 *)(this + 0x518) = *(undefined8 *)(param_2 + 0x80);
LAB_100076248:
  ApplyServerInfo(this);
  this[0x30c] = (WebSession)0x1;
  *(undefined4 *)(this + 800) = 0;
  *(undefined4 *)(this + 0x318) = 0xffffffff;
  *(undefined8 *)(this + 0x328) = 0;
  ApplyPreferredLoginWebApi(this);
  return;
}
