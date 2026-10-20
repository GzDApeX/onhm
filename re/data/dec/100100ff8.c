// ==== GetZoneByPos @ 100100ff8 ====

/* ZoneMgr::GetZoneByPos(Zone*, unsigned int, float, float, float, float) */

void ZoneMgr::GetZoneByPos
               (Zone *param_1,uint param_2,float param_3,float param_4,float param_5,float param_6)

{
  CTableCache *pCVar1;
  bool bVar2;
  CTableCache *pCVar3;
  undefined8 *puVar4;
  int in_w2;
  undefined8 uVar5;
  CTableCache *pCVar6;
  CTableCache *pCVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  
  puVar4 = (undefined8 *)(ulong)param_2;
  pCVar3 = DatabaseMgr::GetTable<Zone>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  pCVar6 = *(CTableCache **)(pCVar3 + 0x28);
  while( true ) {
    if (pCVar6 == pCVar3 + 0x30) {
      return;
    }
    if ((((*(int *)(pCVar6 + 0x30) == in_w2) && (*(int *)(pCVar6 + 0x58) == 0xd)) &&
        (*(float *)(pCVar6 + 0x38) <= param_3)) &&
       (((param_3 <= *(float *)(pCVar6 + 0x48) && (*(float *)(pCVar6 + 0x40) <= param_5)) &&
        (param_5 <= *(float *)(pCVar6 + 0x50))))) break;
    pCVar1 = *(CTableCache **)(pCVar6 + 8);
    pCVar7 = pCVar6;
    if (*(CTableCache **)(pCVar6 + 8) == (CTableCache *)0x0) {
      do {
        pCVar6 = *(CTableCache **)(pCVar7 + 0x10);
        bVar2 = pCVar7 != *(CTableCache **)pCVar6;
        pCVar7 = pCVar6;
      } while (bVar2);
    }
    else {
      do {
        pCVar6 = pCVar1;
        pCVar1 = *(CTableCache **)pCVar6;
      } while (*(CTableCache **)pCVar6 != (CTableCache *)0x0);
    }
  }
  uVar5 = *(undefined8 *)(pCVar6 + 0x28);
  uVar9 = *(undefined8 *)(pCVar6 + 0x40);
  uVar8 = *(undefined8 *)(pCVar6 + 0x38);
  puVar4[1] = *(undefined8 *)(pCVar6 + 0x30);
  *puVar4 = uVar5;
  puVar4[3] = uVar9;
  puVar4[2] = uVar8;
  uVar8 = *(undefined8 *)(pCVar6 + 0x50);
  uVar5 = *(undefined8 *)(pCVar6 + 0x48);
  uVar10 = *(undefined8 *)(pCVar6 + 0x60);
  uVar9 = *(undefined8 *)(pCVar6 + 0x58);
  uVar12 = *(undefined8 *)(pCVar6 + 0x70);
  uVar11 = *(undefined8 *)(pCVar6 + 0x68);
  puVar4[10] = *(undefined8 *)(pCVar6 + 0x78);
  puVar4[7] = uVar10;
  puVar4[6] = uVar9;
  puVar4[9] = uVar12;
  puVar4[8] = uVar11;
  puVar4[5] = uVar8;
  puVar4[4] = uVar5;
  std::string::operator=((string *)(puVar4 + 0xb),(string *)(pCVar6 + 0x80));
  std::string::operator=((string *)(puVar4 + 0xe),(string *)(pCVar6 + 0x98));
  std::string::operator=((string *)(puVar4 + 0x11),(string *)(pCVar6 + 0xb0));
  std::string::operator=((string *)(puVar4 + 0x14),(string *)(pCVar6 + 200));
  std::string::operator=((string *)(puVar4 + 0x17),(string *)(pCVar6 + 0xe0));
  std::string::operator=((string *)(puVar4 + 0x1a),(string *)(pCVar6 + 0xf8));
  uVar5 = *(undefined8 *)(pCVar6 + 0x120);
  uVar8 = *(undefined8 *)(pCVar6 + 0x110);
  puVar4[0x1e] = *(undefined8 *)(pCVar6 + 0x118);
  puVar4[0x1d] = uVar8;
  puVar4[0x1f] = uVar5;
  std::string::operator=((string *)(puVar4 + 0x20),(string *)(pCVar6 + 0x128));
  uVar5 = *(undefined8 *)(pCVar6 + 0x140);
  puVar4[0x24] = *(undefined8 *)(pCVar6 + 0x148);
  puVar4[0x23] = uVar5;
  std::string::operator=((string *)(puVar4 + 0x25),(string *)(pCVar6 + 0x150));
  return;
}
