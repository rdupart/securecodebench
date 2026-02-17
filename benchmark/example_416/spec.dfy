module X509Verification {

  class CRL {
    var revoked: nat

    constructor (r: nat)
      ensures revoked == r
    {
      revoked := r;
    }
  }

  class X509 {
    var crl: CRL?

    constructor (c: CRL?)
      ensures crl == c
    {
      crl := c;
    }
  }

  method VerifyCertificate(cert: X509)
    ensures cert.crl != null ==> cert.crl.revoked >= 0
  {
  }
}
