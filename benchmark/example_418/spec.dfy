module SecurityFix {

  // A dummy class to simulate a key pointer that can be null
  class RC4Key { }

  class RdpRdp {
    var decrypt_use_count: int
    var rc4_decrypt_key: RC4Key?

    constructor(decrypt_use_count: int, rc4_decrypt_key: RC4Key?)
      ensures this.decrypt_use_count == decrypt_use_count
      ensures this.rc4_decrypt_key == rc4_decrypt_key
    {
      this.decrypt_use_count := decrypt_use_count;
      this.rc4_decrypt_key := rc4_decrypt_key;
    }
  }

  method SecurityDecrypt(rdp: RdpRdp?) returns (result: bool)
    requires rdp != null
    ensures result ==> (rdp.decrypt_use_count < 4096)
  {
    if rdp.rc4_decrypt_key == null {
      return false;
    }
    if rdp.decrypt_use_count >= 4096 {
      return false;
    }
    return true;
  }
}
