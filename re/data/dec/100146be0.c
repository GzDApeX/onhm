// ==== LoadingDone @ 100146be0 ====

/* StaticObject::LoadingDone(ThreadLoadingDesc*) */

void StaticObject::LoadingDone(ThreadLoadingDesc *param_1)

{
  int iVar1;
  undefined *puVar2;
  long *plVar3;
  char *pcVar4;
  long lVar5;
  IReadFile *pIVar6;
  ThreadLoadingDesc *pTVar7;
  long *plVar8;
  ulonglong uVar9;
  
  uVar9 = **(ulonglong **)(param_1 + 0x10);
  operator_delete(*(ulonglong **)(param_1 + 0x10));
  *(undefined8 *)(param_1 + 0x10) = 0;
  plVar8 = *(long **)(param_1 + 8);
  plVar3 = (long *)ObjectMgr::GetStaticObject(*(ObjectMgr **)PTR_s_instance_100f7dbe0,uVar9);
  puVar2 = PTR_s_instance_100f7db88;
  if (plVar3 == plVar8) {
    iVar1 = *(int *)(param_1 + 0x24);
    if (0 < iVar1 || iVar1 == -2) {
      if (iVar1 != -2) {
        lVar5 = Application::GetIrrDevice(*(Application **)PTR_s_instance_100f7db88);
        pTVar7 = param_1 + 0x30;
        if ((char)param_1[0x47] < '\0') {
          pTVar7 = *(ThreadLoadingDesc **)pTVar7;
        }
        pIVar6 = (IReadFile *)
                 (**(code **)(**(long **)(lVar5 + 0x68) + 0x20))
                           (*(long **)(lVar5 + 0x68),*(undefined8 *)(param_1 + 0x18),
                            *(undefined4 *)(param_1 + 0x24),pTVar7,0);
        glitch::collada::CResFileManager::get
                  (glitch::collada::CResFileManager::Inst,pIVar6,true,false);
        iVar1 = *(int *)(pIVar6 + 8);
        *(int *)(pIVar6 + 8) = iVar1 + -1;
        if (iVar1 + -1 == 0) {
          (**(code **)(*(long *)pIVar6 + 0x10))(pIVar6);
          (**(code **)(*(long *)pIVar6 + 8))(pIVar6);
        }
      }
      (**(code **)(*plVar8 + 0x2a0))(plVar8,0);
      (**(code **)(plVar8[4] + 0xf8))
                (plVar8 + 4,
                 *(undefined8 *)(*(long *)(*(long *)(*(long *)puVar2 + 0x138) + 0x18) + 8));
    }
    *(undefined4 *)((long)plVar8 + 0x63c) = 0xffffffff;
    pcVar4 = *(char **)(param_1 + 0x18);
  }
  else {
    pcVar4 = *(char **)(param_1 + 0x18);
  }
  if (pcVar4 != (char *)0x0) {
    CLoadingThread::DeleteBuffer(pcVar4,*(int *)(param_1 + 0x24));
    return;
  }
  return;
}
