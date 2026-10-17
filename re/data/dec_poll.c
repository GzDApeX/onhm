// ==== Poll @ 100bf5854 ====

/* onhm_ios_auth::Poll(onhm_ios_auth::EndpointSnapshot const&, onhm_ios_auth::Result&) */

void onhm_ios_auth::Poll(EndpointSnapshot *param_1,Result *param_2)

{
  FUN_100bf585c(param_1,param_2,0);
  return;
}



// ==== IsSupportedEndpointSnapshot @ 100bf67a8 ====

/* onhm_ios_auth::IsSupportedEndpointSnapshot(onhm_ios_auth::EndpointSnapshot const&) */

undefined8 onhm_ios_auth::IsSupportedEndpointSnapshot(EndpointSnapshot *param_1)

{
  int iVar1;
  EndpointSnapshot EVar2;
  EndpointSnapshot EVar3;
  EndpointSnapshot EVar4;
  int iVar5;
  size_t sVar6;
  EndpointSnapshot *pEVar7;
  size_t sVar8;
  EndpointSnapshot *pEVar9;
  EndpointSnapshot *pEVar10;
  char *pcVar11;
  EndpointSnapshot *pEVar12;
  undefined **ppuVar13;
  size_t sVar14;
  size_t sVar15;
  long lVar16;
  
  if ((char)param_1[0x17] < '\0') {
    if (*(long *)(param_1 + 8) != 8) {
      return 0;
    }
    if (**(long **)param_1 != 0x625f63696c627570) {
      return 0;
    }
    if ((*(long *)(param_1 + 8) == 8) && (**(long **)param_1 == 0x635f63696c627570))
    goto LAB_100bf6804;
    if (*(long *)(param_1 + 8) != 8) {
      return 0;
    }
    pEVar9 = *(EndpointSnapshot **)param_1;
  }
  else {
    pEVar9 = param_1;
    if (param_1[0x17] != (EndpointSnapshot)0x8 || *(long *)param_1 != 0x625f63696c627570) {
      return 0;
    }
  }
  if (*(long *)pEVar9 != 0x625f63696c627570) {
    return 0;
  }
LAB_100bf6804:
  pEVar12 = *(EndpointSnapshot **)(param_1 + 0x18);
  EVar2 = param_1[0x2f];
  pEVar10 = *(EndpointSnapshot **)(param_1 + 0x30);
  sVar14 = *(size_t *)(param_1 + 0x20);
  EVar3 = param_1[0x47];
  sVar15 = *(size_t *)(param_1 + 0x38);
  pEVar9 = *(EndpointSnapshot **)(param_1 + 0x48);
  EVar4 = param_1[0x5f];
  sVar8 = *(size_t *)(param_1 + 0x50);
  ppuVar13 = &PTR_s_18_167_142_163_100f7a7a8;
  lVar16 = 0x80;
  iVar1 = *(int *)(param_1 + 0x60);
  do {
    pcVar11 = ppuVar13[-2];
    sVar6 = _strlen(pcVar11);
    if ((char)EVar2 < '\0') {
      if (sVar6 == sVar14) {
        pEVar7 = pEVar12;
        if (sVar14 == 0xffffffffffffffff) {
                    /* WARNING: Subroutine does not return */
          FUN_10000f58c();
        }
        goto LAB_100bf6898;
      }
    }
    else {
      pEVar7 = param_1 + 0x18;
      if (sVar6 == (byte)EVar2) {
LAB_100bf6898:
        iVar5 = _memcmp(pEVar7,pcVar11,sVar6);
        if (iVar5 == 0) {
          pcVar11 = ppuVar13[-1];
          sVar6 = _strlen(pcVar11);
          if ((char)EVar3 < '\0') {
            if (sVar6 == sVar15) {
              pEVar7 = pEVar10;
              if (sVar15 == 0xffffffffffffffff) {
                    /* WARNING: Subroutine does not return */
                FUN_10000f58c();
              }
              goto LAB_100bf68dc;
            }
          }
          else {
            pEVar7 = param_1 + 0x30;
            if (sVar6 == (byte)EVar3) {
LAB_100bf68dc:
              iVar5 = _memcmp(pEVar7,pcVar11,sVar6);
              if (iVar5 == 0) {
                pcVar11 = *ppuVar13;
                sVar6 = _strlen(pcVar11);
                if ((char)EVar4 < '\0') {
                  if (sVar6 == sVar8) {
                    pEVar7 = pEVar9;
                    if (sVar8 == 0xffffffffffffffff) {
                    /* WARNING: Subroutine does not return */
                      FUN_10000f58c();
                    }
                    goto LAB_100bf6928;
                  }
                }
                else {
                  pEVar7 = param_1 + 0x48;
                  if (sVar6 == (byte)EVar4) {
LAB_100bf6928:
                    iVar5 = _memcmp(pEVar7,pcVar11,sVar6);
                    if ((iVar5 == 0) && (iVar1 == *(int *)(ppuVar13 + 1))) {
                      return 1;
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    ppuVar13 = ppuVar13 + 4;
    lVar16 = lVar16 + -0x20;
    if (lVar16 == 0) {
      return 0;
    }
  } while( true );
}



// ==== ConfiguredLocalEndpoints @ 100bf671c ====

/* onhm_ios_auth::ConfiguredLocalEndpoints() */

void __thiscall onhm_ios_auth::ConfiguredLocalEndpoints(onhm_ios_auth *this)

{
  char *in_x8;
  
  in_x8[0x60] = '\0';
  in_x8[0x61] = '\0';
  in_x8[0x62] = '\0';
  in_x8[99] = '\0';
  in_x8[0x48] = '\0';
  in_x8[0x49] = '\0';
  in_x8[0x4a] = '\0';
  in_x8[0x4b] = '\0';
  in_x8[0x4c] = '\0';
  in_x8[0x4d] = '\0';
  in_x8[0x4e] = '\0';
  in_x8[0x4f] = '\0';
  in_x8[0x40] = '\0';
  in_x8[0x41] = '\0';
  in_x8[0x42] = '\0';
  in_x8[0x43] = '\0';
  in_x8[0x44] = '\0';
  in_x8[0x45] = '\0';
  in_x8[0x46] = '\0';
  in_x8[0x47] = '\0';
  in_x8[0x58] = '\0';
  in_x8[0x59] = '\0';
  in_x8[0x5a] = '\0';
  in_x8[0x5b] = '\0';
  in_x8[0x5c] = '\0';
  in_x8[0x5d] = '\0';
  in_x8[0x5e] = '\0';
  in_x8[0x5f] = '\0';
  in_x8[0x50] = '\0';
  in_x8[0x51] = '\0';
  in_x8[0x52] = '\0';
  in_x8[0x53] = '\0';
  in_x8[0x54] = '\0';
  in_x8[0x55] = '\0';
  in_x8[0x56] = '\0';
  in_x8[0x57] = '\0';
  in_x8[0x28] = '\0';
  in_x8[0x29] = '\0';
  in_x8[0x2a] = '\0';
  in_x8[0x2b] = '\0';
  in_x8[0x2c] = '\0';
  in_x8[0x2d] = '\0';
  in_x8[0x2e] = '\0';
  in_x8[0x2f] = '\0';
  in_x8[0x20] = '\0';
  in_x8[0x21] = '\0';
  in_x8[0x22] = '\0';
  in_x8[0x23] = '\0';
  in_x8[0x24] = '\0';
  in_x8[0x25] = '\0';
  in_x8[0x26] = '\0';
  in_x8[0x27] = '\0';
  in_x8[0x38] = '\0';
  in_x8[0x39] = '\0';
  in_x8[0x3a] = '\0';
  in_x8[0x3b] = '\0';
  in_x8[0x3c] = '\0';
  in_x8[0x3d] = '\0';
  in_x8[0x3e] = '\0';
  in_x8[0x3f] = '\0';
  in_x8[0x30] = '\0';
  in_x8[0x31] = '\0';
  in_x8[0x32] = '\0';
  in_x8[0x33] = '\0';
  in_x8[0x34] = '\0';
  in_x8[0x35] = '\0';
  in_x8[0x36] = '\0';
  in_x8[0x37] = '\0';
  in_x8[8] = '\0';
  in_x8[9] = '\0';
  in_x8[10] = '\0';
  in_x8[0xb] = '\0';
  in_x8[0xc] = '\0';
  in_x8[0xd] = '\0';
  in_x8[0xe] = '\0';
  in_x8[0xf] = '\0';
  in_x8[0] = '\0';
  in_x8[1] = '\0';
  in_x8[2] = '\0';
  in_x8[3] = '\0';
  in_x8[4] = '\0';
  in_x8[5] = '\0';
  in_x8[6] = '\0';
  in_x8[7] = '\0';
  in_x8[0x18] = '\0';
  in_x8[0x19] = '\0';
  in_x8[0x1a] = '\0';
  in_x8[0x1b] = '\0';
  in_x8[0x1c] = '\0';
  in_x8[0x1d] = '\0';
  in_x8[0x1e] = '\0';
  in_x8[0x1f] = '\0';
  in_x8[0x10] = '\0';
  in_x8[0x11] = '\0';
  in_x8[0x12] = '\0';
  in_x8[0x13] = '\0';
  in_x8[0x14] = '\0';
  in_x8[0x15] = '\0';
  in_x8[0x16] = '\0';
  in_x8[0x17] = '\0';
  std::string::assign(in_x8);
  std::string::assign(in_x8 + 0x18);
  std::string::assign(in_x8 + 0x30);
  std::string::assign(in_x8 + 0x48);
  in_x8[0x60] = 'c';
  in_x8[0x61] = '\x1b';
  in_x8[0x62] = '\0';
  in_x8[99] = '\0';
  return;
}



// ==== FUN_100255b58 @ 100255b58 ====

void FUN_100255b58(long param_1,onhm_ios_auth *param_2)

{
  undefined *puVar1;
  undefined4 uVar2;
  
  onhm_ios_auth::ConfiguredLocalEndpoints(param_2);
  puVar1 = PTR_s_instance_100f7da58;
  WebSession::GetPreferredAuthBaseUrl(*(WebSession **)PTR_s_instance_100f7da58);
  std::string::assign((char *)(param_1 + 0x18));
  WebSession::GetPreferredUpdateUrl(*(WebSession **)puVar1);
  std::string::assign((char *)(param_1 + 0x30));
  WebSession::GetPreferredWorldHost(*(WebSession **)puVar1);
  std::string::assign((char *)(param_1 + 0x48));
  uVar2 = WebSession::GetPreferredWorldPort();
  *(undefined4 *)(param_1 + 0x60) = uVar2;
  return;
}



