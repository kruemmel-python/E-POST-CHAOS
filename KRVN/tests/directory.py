"""Run the C++ public directory integration test against a real broker."""
import os
import subprocess as sp
import sys
import tempfile
from pathlib import Path

target=Path(sys.argv[1]).resolve()
ext='.exe' if os.name=='nt' else ''
with tempfile.TemporaryDirectory() as temp:
 ca=Path(temp)/'test.pem'
 key=Path(temp)/'test.key'
 sp.run(['openssl','req','-x509','-newkey','rsa:2048','-nodes','-days','1','-subj','/CN=localhost','-addext','subjectAltName=IP:127.0.0.1','-keyout',key,'-out',ca],check=True,capture_output=True)
 proc=sp.Popen([target/('KrvnBroker'+ext),'-listen','127.0.0.1:0','-cert',ca,'-key',key],stdin=sp.PIPE,stdout=sp.PIPE,creationflags=getattr(sp,'CREATE_NO_WINDOW',0))
 try:
  addr=proc.stdout.readline().split()[1].split(b'=')[1].decode()
  sp.run([target/('directory'+ext),addr,ca],check=True,timeout=45)
 finally:
  proc.kill()
  proc.wait()
