// ==== RecreateWeb @ 10007bccc ====

/* WebSession::RecreateWeb(XPlayerLib::Web**) */

void __thiscall WebSession::RecreateWeb(WebSession *this,Web **param_1)

{
  ulong uVar1;
  ulong uVar2;
  long lVar3;
  Web *pWVar4;
  size_t sVar5;
  undefined8 ****ppppuVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  char *pcVar9;
  undefined8 ***local_78;
  size_t sStack_70;
  undefined8 local_68;
  
  if (*param_1 != (Web *)0x0) {
    (**(code **)(*(long *)*param_1 + 8))();
    *param_1 = (Web *)0x0;
  }
  pWVar4 = (Web *)XPlayerLib::Web::GetInstance();
  if ((*(long *)(this + 0x48) != 0) &&
     (*(int *)(*(long *)(this + 0x40) + 0x10) == 5 || *(int *)(*(long *)(this + 0x40) + 0x10) == 3))
  {
    lVar3 = 0;
    if (*(int *)(this + 0x310) - 3U < 3) {
      lVar3 = (ulong)(*(int *)(this + 0x310) - 3U) + 1;
    }
    pcVar9 = (&PTR_s_https___b_api_worldofchaos_is_op_100e71398)[lVar3 * 7];
    sVar5 = _strlen(pcVar9);
    if (0x7ffffffffffffff6 < sVar5) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar5 < 0x17) {
      local_68 = CONCAT17((char)sVar5,(undefined7)local_68);
      ppppuVar6 = &local_78;
    }
    else {
      uVar1 = (sVar5 & 0x7ffffffffffffff8) + 8;
      uVar2 = 0x19;
      if (uVar1 != 0x18) {
        uVar2 = uVar1;
      }
      ppppuVar6 = operator_new(uVar2);
      local_68 = uVar2 | 0x8000000000000000;
      local_78 = ppppuVar6;
      sStack_70 = sVar5;
    }
    _memmove(ppppuVar6,pcVar9,sVar5);
    *(undefined1 *)((long)ppppuVar6 + sVar5) = 0;
    (**(code **)(*(long *)pWVar4 + 0x10))
              (pWVar4,&local_78,*(long *)PTR_s_instance_100f7da70 + 0x116f0,
               *(long *)PTR_s_instance_100f7da70 + 0x11708);
    if ((long)local_68 < 0) {
      operator_delete(local_78);
    }
  }
  puVar7 = operator_new(0x10);
  *puVar7 = &PTR_FUN_100e70e00;
  puVar8 = operator_new(0x20);
  *puVar8 = &PTR_FUN_100e71550;
  puVar8[1] = this;
  puVar8[2] = OnWebRequestEvent;
  puVar8[3] = 0;
  puVar7[1] = puVar8;
  FUN_100045e2c(pWVar4,0,puVar7);
  puVar7 = operator_new(0x10);
  *puVar7 = &PTR_FUN_100e70e00;
  puVar8 = operator_new(0x20);
  *puVar8 = &PTR_FUN_100e71550;
  puVar8[1] = this;
  puVar8[2] = OnWebRequestEvent;
  puVar8[3] = 0;
  puVar7[1] = puVar8;
  FUN_100045e2c(pWVar4,3,puVar7);
  puVar7 = operator_new(0x10);
  *puVar7 = &PTR_FUN_100e70e00;
  puVar8 = operator_new(0x20);
  *puVar8 = &PTR_FUN_100e71550;
  puVar8[1] = this;
  puVar8[2] = OnWebRequestEvent;
  puVar8[3] = 0;
  puVar7[1] = puVar8;
  FUN_100045e2c(pWVar4,4,puVar7);
  puVar7 = operator_new(0x10);
  *puVar7 = &PTR_FUN_100e70e00;
  puVar8 = operator_new(0x20);
  *puVar8 = &PTR_FUN_100e71550;
  puVar8[1] = this;
  puVar8[2] = OnWebRequestEvent;
  puVar8[3] = 0;
  puVar7[1] = puVar8;
  FUN_100045e2c(pWVar4,1,puVar7);
  puVar7 = operator_new(0x10);
  *puVar7 = &PTR_FUN_100e70e00;
  puVar8 = operator_new(0x20);
  *puVar8 = &PTR_FUN_100e71550;
  puVar8[1] = this;
  puVar8[2] = OnWebRequestEvent;
  puVar8[3] = 0;
  puVar7[1] = puVar8;
  FUN_100045e2c(pWVar4,2,puVar7);
  puVar7 = operator_new(0x10);
  *puVar7 = &PTR_FUN_100e70e00;
  puVar8 = operator_new(0x20);
  *puVar8 = &PTR_FUN_100e71550;
  puVar8[1] = this;
  puVar8[2] = OnWebRequestEvent;
  puVar8[3] = 0;
  puVar7[1] = puVar8;
  FUN_100045e2c(pWVar4,5,puVar7);
  puVar7 = operator_new(0x10);
  *puVar7 = &PTR_FUN_100e70e00;
  puVar8 = operator_new(0x20);
  *puVar8 = &PTR_FUN_100e71550;
  puVar8[1] = this;
  puVar8[2] = OnWebRequestEvent;
  puVar8[3] = 0;
  puVar7[1] = puVar8;
  FUN_100045e2c(pWVar4,6,puVar7);
  *param_1 = pWVar4;
  return;
}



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



// ==== DoNextAction @ 10007b138 ====

/* WebSession::DoNextAction(bool) */

void __thiscall WebSession::DoNextAction(WebSession *this,bool param_1)

{
  long lVar1;
  long *plVar2;
  uint uVar3;
  char cVar4;
  uint uVar5;
  ulong uVar6;
  long lVar7;
  code *pcVar8;
  long *plVar9;
  ulong uVar10;
  undefined **local_b0 [3];
  void *local_98;
  char local_81;
  void *local_78;
  char local_61;
  void *local_60;
  char local_49;
  
  if (this[0x30c] == (WebSession)0x1) {
    while (lVar7 = *(long *)(this + 0x48), lVar7 != 0) {
      plVar9 = *(long **)(this + 0x40);
      if (param_1 == false) {
        lVar1 = *plVar9;
        plVar2 = (long *)plVar9[1];
        *(long **)(lVar1 + 8) = plVar2;
        *plVar2 = lVar1;
        *(long *)(this + 0x48) = lVar7 + -1;
        if (*(char *)((long)plVar9 + 0x5f) < '\0') {
          operator_delete((void *)plVar9[9]);
          if (-1 < *(char *)((long)plVar9 + 0x47)) goto LAB_10007b1b0;
LAB_10007b2ac:
          operator_delete((void *)plVar9[6]);
          cVar4 = *(char *)((long)plVar9 + 0x2f);
        }
        else {
          if (*(char *)((long)plVar9 + 0x47) < '\0') goto LAB_10007b2ac;
LAB_10007b1b0:
          cVar4 = *(char *)((long)plVar9 + 0x2f);
        }
        if (cVar4 < '\0') {
          operator_delete((void *)plVar9[3]);
        }
        operator_delete(plVar9);
        if (*(long **)(this + 0x10) != (long *)0x0) {
          (**(code **)(**(long **)(this + 0x10) + 8))();
        }
        *(undefined8 *)(this + 0x10) = 0;
        if (*(long *)(this + 0x48) == 0) {
          return;
        }
        plVar9 = *(long **)(this + 0x40);
      }
      if ((*(byte *)((long)plVar9 + 0x14) & 1) != 0) {
        return;
      }
      *(undefined1 *)((long)plVar9 + 0x14) = 1;
      uVar3 = *(uint *)(plVar9 + 2);
      uVar10 = (ulong)uVar3;
      param_1 = uVar10 < 0x15;
      if (uVar3 < 0x15) {
        pcVar8 = *(code **)(this + uVar10 * 0x10 + 0x1a0);
        uVar6 = *(ulong *)(this + uVar10 * 0x10 + 0x1a0 + 8);
        if ((uVar6 & 1) != 0) {
          pcVar8 = *(code **)(*(long *)(this + ((long)uVar6 >> 1)) + ((ulong)pcVar8 & 0xffffffff));
        }
        uVar6 = (*pcVar8)();
        if ((uVar6 & 1) != 0) {
          return;
        }
        if (uVar3 == 5 || uVar3 == 3) {
          FUN_10008058c(local_b0,1,0);
          pcVar8 = *(code **)(this + uVar10 * 0x10 + 0x50);
          if ((*(ulong *)(this + uVar10 * 0x10 + 0x58) & 1) != 0) {
            pcVar8 = *(code **)(*(long *)(this + ((long)*(ulong *)(this + uVar10 * 0x10 + 0x58) >> 1
                                                 )) + ((ulong)pcVar8 & 0xffffffff));
          }
          (*pcVar8)(this + ((long)*(ulong *)(this + uVar10 * 0x10 + 0x58) >> 1),
                    *(undefined8 *)(this + 0x10),local_b0);
          DoNextAction(this,false);
          local_b0[0] = &PTR_FUN_100e714e0;
          if (local_49 < '\0') {
            operator_delete(local_60);
          }
          if (local_61 < '\0') {
            operator_delete(local_78);
          }
          local_b0[0] = &PTR_FUN_100e71030;
          if (-1 < local_81) {
            return;
          }
          operator_delete(local_98);
          return;
        }
        if ((uVar3 & 0x1e) != 0x12) {
          return;
        }
        if (uVar3 == 0x13) {
          this[0x30d] = (WebSession)0x0;
          *(undefined4 *)(this + 800) = 0;
          *(undefined4 *)(this + 0x318) = 0xffffffff;
          *(undefined8 *)(this + 0x328) = 0;
          uVar5 = -(*(int *)(this + 0x314) + 1U);
          uVar3 = *(int *)(this + 0x314) + 1U & 3;
          if (-1 < (int)uVar5) {
            uVar3 = -(uVar5 & 3);
          }
          *(uint *)(this + 0x314) = uVar3;
        }
        else {
          this[0x331] = (WebSession)0x0;
        }
        FUN_10007b384(this + 0x38);
        if (*(long **)(this + 0x10) != (long *)0x0) {
          (**(code **)(**(long **)(this + 0x10) + 8))();
          *(undefined8 *)(this + 0x10) = 0;
        }
      }
      if (((byte)this[0x30c] & 1) == 0) {
        return;
      }
    }
  }
  return;
}



