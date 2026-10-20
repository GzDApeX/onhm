"""Decrypt the "OnDev V2" shell's dex payload from the 2.5.1 Android APK, offline.

The APK's classes.dex is only the shell (on.dev.shell.ShellAppFactory, an AppComponentFactory).
At startup it reads assets/ondev/k (69 bytes: "OKDF", mode, 16-byte salt, 48 wrapped bytes),
derives HKDF-SHA256(salt, pepper || certSetHash, "ondev-dexkey-v2", 48) where certSetHash is
SHA-256 over the sorted SHA-256s of the certificates in META-INF/CERT.RSA (mode 0x11 only),
XORs it onto the wrapped bytes -> AES-256 key (32) + IV (16), and decrypts assets/ondev/p
(AES-CBC/PKCS5) into an "ODEX" container: magic, u16 len + skipped bytes, u16 count, then
count x (u32 size, dex bytes), all big-endian. The dexes are loaded with a DexClassLoader.

Because the key is bound to the original signing certificate, a re-signed APK can't decrypt
it; so we decrypt it here (with the original CERT.RSA) and ship the plain dexes instead.

Usage: python3 -I ondev_unpack.py <k> <p> <CERT.RSA> <out_dir>   -> out_dir/classes*.dex
Only parses data; nothing from the APK is executed.
"""
import hashlib
import hmac
import os
import subprocess
import sys
import tempfile

PEPPER_A = bytes.fromhex("7a1c449e03b5226fd18e5c30a749eb1260f39d412bc87406bf551ae93892cd7e")
PEPPER_B = bytes.fromhex("13f0286b9a4dc1075eb236881fe4730a9522d74c61be09f5803ca617d24b6e91")
INFO = b"ondev-dexkey-v2"


def hkdf(salt, ikm, info, n):
    prk = hmac.new(salt or bytes(32), ikm, hashlib.sha256).digest()
    out, t, i = b"", b"", 1
    while len(out) < n:
        t = hmac.new(prk, t + info + bytes([i]), hashlib.sha256).digest()
        out += t
        i += 1
    return out[:n]


def cert_set_hash(cert_rsa):
    """SHA-256 over the sorted SHA-256s of each DER certificate in a PKCS#7 signature block."""
    pem = subprocess.run(["openssl", "pkcs7", "-inform", "DER", "-in", cert_rsa, "-print_certs"],
                         check=True, capture_output=True).stdout.decode()
    hashes = []
    for block in pem.split("-----BEGIN CERTIFICATE-----")[1:]:
        body = "-----BEGIN CERTIFICATE-----" + block.split("-----END CERTIFICATE-----")[0] + \
            "-----END CERTIFICATE-----\n"
        der = subprocess.run(["openssl", "x509", "-outform", "DER"], input=body.encode(),
                             check=True, capture_output=True).stdout
        hashes.append(hashlib.sha256(der).digest())
    hashes.sort()
    return hashlib.sha256(b"".join(hashes)).digest()


def unwrap_key(k, cert_rsa):
    if len(k) != 0x45 or k[:4] != b"OKDF":
        return bytes(b ^ 0x5A for b in k)
    mode, salt, wrapped = k[4], k[5:21], k[21:69]
    bound = cert_set_hash(cert_rsa) if mode == 0x11 else b""
    pepper = bytes(a ^ b for a, b in zip(PEPPER_A, PEPPER_B))
    mask = hkdf(salt, pepper + bound, INFO, 48)
    return bytes(a ^ b for a, b in zip(wrapped, mask))


def aes_cbc_decrypt(data, key, iv):
    with tempfile.NamedTemporaryFile() as f:
        f.write(data)
        f.flush()
        return subprocess.run(["openssl", "enc", "-d", "-aes-256-cbc", "-K", key.hex(),
                               "-iv", iv.hex(), "-in", f.name], check=True,
                              capture_output=True).stdout


def unpack(container):
    if container[:4] != b"ODEX":
        raise ValueError("bad ODEX container")
    pos = 4
    skip = int.from_bytes(container[pos:pos + 2], "big")
    pos += 2 + skip
    count = int.from_bytes(container[pos:pos + 2], "big")
    pos += 2
    dexes = []
    for _ in range(count):
        size = int.from_bytes(container[pos:pos + 4], "big")
        pos += 4
        dexes.append(container[pos:pos + size])
        pos += size
    if pos != len(container):
        raise ValueError("trailing data after ODEX container")
    return dexes


def main(k_path, p_path, cert_rsa, out_dir):
    keyiv = unwrap_key(open(k_path, "rb").read(), cert_rsa)
    plain = aes_cbc_decrypt(open(p_path, "rb").read(), keyiv[:32], keyiv[32:48])
    dexes = unpack(plain)
    os.makedirs(out_dir, exist_ok=True)
    for i, dex in enumerate(dexes):
        if dex[:4] != b"dex\n":
            raise ValueError(f"payload {i} is not a dex")
        name = "classes.dex" if i == 0 else f"classes{i + 1}.dex"
        with open(os.path.join(out_dir, name), "wb") as f:
            f.write(dex)
        print(name, len(dex))


if __name__ == "__main__":
    main(*sys.argv[1:5])
