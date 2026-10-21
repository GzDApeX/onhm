// ==== SendGetGsAddr @ 10003be88 ====

/* CGameSession::SendGetGsAddr(unsigned int, std::string const&) */

void CGameSession::SendGetGsAddr(uint param_1,string *param_2)

{
  undefined8 *****pppppuVar1;
  long *plVar2;
  size_t sVar3;
  ulong uVar4;
  undefined8 *puVar5;
  byte bVar6;
  bool bVar7;
  ulong uVar8;
  int iVar9;
  void *pvVar10;
  string *psVar11;
  long lVar12;
  uint uVar13;
  undefined8 *puVar14;
  undefined8 *puVar15;
  long *plVar16;
  string local_90;
  undefined7 uStack_8f;
  char local_79;
  undefined8 ****local_78;
  ulong uStack_70;
  byte local_61;
  
  pvVar10 = (void *)(ulong)param_1;
  lVar12 = *(long *)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x110) + 0x58);
  uVar13 = (uint)param_2;
  if (((lVar12 != 0) && (*(int *)(lVar12 + 8) == 4)) &&
     (uVar13 == *(uint *)((long)pvVar10 + 0x118c0))) {
    return;
  }
  *(undefined1 *)((long)pvVar10 + 0x117a2) = 1;
  LobbySession::GetGsNameFromWorldId(uVar13);
  plVar16 = *(long **)((long)pvVar10 + 0x11820);
  if (plVar16 != (long *)0x0) {
    uVar8 = uStack_70;
    pppppuVar1 = (undefined8 *****)local_78;
    if (-1 < (char)local_61) {
      uVar8 = (ulong)local_61;
      pppppuVar1 = &local_78;
    }
    do {
      while( true ) {
        plVar2 = (long *)plVar16[4];
        uVar4 = plVar16[5];
        if (-1 < (char)*(byte *)((long)plVar16 + 0x37)) {
          plVar2 = plVar16 + 4;
          uVar4 = (ulong)*(byte *)((long)plVar16 + 0x37);
        }
        sVar3 = uVar4;
        if (uVar8 <= uVar4) {
          sVar3 = uVar8;
        }
        iVar9 = _memcmp(pppppuVar1,plVar2,sVar3);
        bVar7 = uVar8 < uVar4;
        if (iVar9 != 0) {
          bVar7 = iVar9 < 0;
        }
        if (bVar7) break;
        iVar9 = _memcmp(plVar2,pppppuVar1,sVar3);
        bVar7 = uVar4 < uVar8;
        if (iVar9 != 0) {
          bVar7 = iVar9 < 0;
        }
        if (!bVar7) {
          if (plVar16 != (long *)((long)pvVar10 + 0x11820)) {
            local_79 = '\0';
            local_90 = (string)0x0;
            puVar14 = *(undefined8 **)((long)pvVar10 + 0x117e8);
            puVar15 = *(undefined8 **)((long)pvVar10 + 0x117f0);
            goto LAB_10003bfd8;
          }
          goto LAB_10003c040;
        }
        plVar16 = (long *)plVar16[1];
        if (plVar16 == (long *)0x0) goto LAB_10003c040;
      }
      plVar16 = (long *)*plVar16;
    } while (plVar16 != (long *)0x0);
  }
LAB_10003c040:
  if (*(LobbySession **)((long)pvVar10 + 0x11780) != (LobbySession *)0x0) {
    LobbySession::sendCreateRoom(*(LobbySession **)((long)pvVar10 + 0x11780),(string *)&local_78);
  }
LAB_10003c050:
  if ((char)local_61 < '\0') {
    operator_delete(local_78);
  }
  return;
LAB_10003bfd8:
  psVar11 = &local_90;
  if (puVar14 == puVar15) goto LAB_10003c084;
  bVar6 = *(byte *)((long)puVar14 + 0x17);
  uVar4 = puVar14[1];
  if (-1 < (char)bVar6) {
    uVar4 = (ulong)bVar6;
  }
  if (uVar8 == uVar4) {
    puVar5 = (void *)*puVar14;
    if (-1 < (char)bVar6) {
      puVar5 = puVar14;
    }
    iVar9 = _memcmp(pppppuVar1,puVar5,uVar8);
    if (iVar9 == 0) {
      std::string::operator=(&local_90,(string *)(puVar14 + 3));
      psVar11 = (string *)CONCAT71(uStack_8f,local_90);
      if (-1 < local_79) {
        psVar11 = &local_90;
      }
      goto LAB_10003c084;
    }
  }
  puVar14 = puVar14 + 6;
  goto LAB_10003bfd8;
LAB_10003c084:
  LGM::SetLocalConfig("tunnelName",(char *)psVar11);
  std::string::operator=((string *)((long)pvVar10 + 0x118a8),&local_90);
  *(uint *)((long)pvVar10 + 0x118c0) = uVar13;
  if (*(LobbySession **)((long)pvVar10 + 0x11780) != (LobbySession *)0x0) {
    LobbySession::SendJoinRoom
              (*(LobbySession **)((long)pvVar10 + 0x11780),(string *)(plVar16 + 0xb),
               *(ushort *)(plVar16 + 0xe),(string *)(plVar16 + 0xf),*(uint *)(plVar16 + 7),
               CallBackLobbyJoinRoom,pvVar10);
  }
  if (local_79 < '\0') {
    operator_delete((void *)CONCAT71(uStack_8f,local_90));
  }
  goto LAB_10003c050;
}
