// ==== SendGetWorldList @ 10003e560 ====

/* CGameSession::SendGetWorldList(std::string const&) */

void __thiscall CGameSession::SendGetWorldList(CGameSession *this,string *param_1)

{
  string *psVar1;
  size_t sVar2;
  undefined8 *puVar3;
  byte bVar4;
  long lVar5;
  bool bVar6;
  int iVar7;
  char *pcVar8;
  size_t sVar9;
  undefined8 ***pppuVar10;
  ulong uVar11;
  WebSession *this_00;
  long lVar12;
  ulong uVar13;
  ulong uVar14;
  undefined8 *puVar15;
  undefined8 **local_78;
  size_t sStack_70;
  undefined8 local_68;
  
  std::string::operator=((string *)(this + 0x11860),param_1);
  lVar12 = *(long *)(this + 0x11848);
  lVar5 = *(long *)(this + 0x11850) - lVar12;
  if (lVar5 != 0) {
    uVar13 = (lVar5 >> 4) * -0x5555555555555555;
    psVar1 = *(string **)param_1;
    sVar9 = *(size_t *)(param_1 + 8);
    if (-1 < (char)param_1[0x17]) {
      psVar1 = param_1;
      sVar9 = (ulong)(byte)param_1[0x17];
    }
    uVar11 = 0;
    uVar14 = 1;
    do {
      puVar15 = (undefined8 *)(lVar12 + uVar11 * 0x30);
      bVar4 = *(byte *)((long)puVar15 + 0x17);
      sVar2 = puVar15[1];
      if (-1 < (char)bVar4) {
        sVar2 = (ulong)bVar4;
      }
      if (sVar2 == sVar9) {
        puVar3 = (void *)*puVar15;
        if (-1 < (char)bVar4) {
          puVar3 = puVar15;
        }
        iVar7 = _memcmp(puVar3,psVar1,sVar9);
        if (iVar7 == 0) {
          std::string::operator=((string *)(this + 0x11878),(string *)(puVar15 + 3));
          break;
        }
      }
      bVar6 = uVar14 <= uVar13;
      lVar5 = uVar13 - uVar14;
      uVar11 = uVar14;
      uVar14 = (ulong)((int)uVar14 + 1);
    } while (bVar6 && lVar5 != 0);
  }
  this_00 = *(WebSession **)PTR_s_instance_100f7da58;
  pcVar8 = (char *)Game::GetGLLiveUid(*(Game **)PTR_s_instance_100f7db88);
  sVar9 = _strlen(pcVar8);
  if (0x7ffffffffffffff6 < sVar9) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (sVar9 < 0x17) {
    local_68 = CONCAT17((char)sVar9,(undefined7)local_68);
    pppuVar10 = &local_78;
  }
  else {
    uVar13 = (sVar9 & 0x7ffffffffffffff8) + 8;
    uVar11 = 0x19;
    if (uVar13 != 0x18) {
      uVar11 = uVar13;
    }
    pppuVar10 = operator_new(uVar11);
    local_68 = uVar11 | 0x8000000000000000;
    local_78 = pppuVar10;
    sStack_70 = sVar9;
  }
  _memmove(pppuVar10,pcVar8,sVar9);
  *(undefined1 *)((long)pppuVar10 + sVar9) = 0;
  WebSession::InitGetWorldsInfo(this_00,(string *)&local_78,param_1);
  if ((long)local_68 < 0) {
    operator_delete(local_78);
  }
  return;
}
