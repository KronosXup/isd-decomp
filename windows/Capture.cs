// Observe a closed LINK image without replacing LINK or MT.
using System;
using System.IO;
using System.Diagnostics;
using System.Threading;
using System.Security.Cryptography;
using System.Text;
public static class Capture {
  public static string Digest(string path) {
    using (Stream f=File.OpenRead(path))
    using (var h=SHA256.Create())
      return BitConverter.ToString(h.ComputeHash(f)).Replace("-", "").ToLowerInvariant();
  }
  // All sampled images are even-sized Win32 PEs.
  static bool Complete(byte[] data) {
    if(data.Length<1024 || data[0]!=77 || data[1]!=90 || (data.Length&1)!=0) return false;
    int pe=BitConverter.ToInt32(data,60);
    if(pe<64 || pe>data.Length-256 || BitConverter.ToUInt32(data,pe)!=0x4550) return false;
    int opt=pe+24, chk=opt+64;
    if(BitConverter.ToUInt16(data,opt)!=0x10b || BitConverter.ToUInt32(data,opt+116)!=0x1160) return false;
    uint expected=BitConverter.ToUInt32(data,chk);
    if (expected == 0) return false;
    uint sum=0;
    for(int i=0;i<data.Length;i+=2) {
      if(i==chk || i==chk+2) continue;
      sum+=(uint)(data[i] + (data[i+1]<<8));
      sum=(sum&65535)+(sum>>16);
    }
    return (sum+(uint)data.Length)==expected;
  }
  static byte[] Read(string file) {
    if(!File.Exists(file)) return null;
    try {
      byte[] data;
      using (var f = new FileStream(file,FileMode.Open,FileAccess.Read,FileShare.ReadWrite|FileShare.Delete)) {
        if(f.Length < 1048576 || f.Length>16777216) return null;
        data=new byte[(int)f.Length];
        for(int n=0;n<data.Length;) { int r=f.Read(data,n,data.Length-n); if(r==0)return null; n+=r; }
      }
      return Complete(data)?data:null;
    } catch(IOException) {return null;} catch(UnauthorizedAccessException) {return null;}
  }
  public static int Build(string tool,string args,string cwd,string exe,string raw,string log) {
    var start = new ProcessStartInfo(tool,args);
    start.WorkingDirectory=cwd; start.UseShellExecute=false; start.CreateNoWindow=true;
    start.RedirectStandardOutput=true; start.RedirectStandardError=true;
    var text = new StringBuilder();
    DataReceivedEventHandler collect = delegate(object sender, DataReceivedEventArgs e) {
      if(e.Data!=null)lock(text)text.AppendLine(e.Data);
    };
    using(var p=new Process()) {
      p.StartInfo=start;p.OutputDataReceived+=collect;p.ErrorDataReceived+=collect;
      var sw=Stopwatch.StartNew();
      p.Start();p.BeginOutputReadLine();p.BeginErrorReadLine();
      byte[] saved=null;
      while(!p.HasExited) {
        if(saved==null)saved=Read(exe);
        if(sw.Elapsed.TotalSeconds>240) {p.Kill();throw new TimeoutException(tool);}
        Thread.Sleep(saved==null?1:40);
      }
      p.WaitForExit();
      File.WriteAllText(log,text.ToString(),Encoding.UTF8);
      if(saved!=null)File.WriteAllBytes(raw,saved);
      return p.ExitCode;
    }
  }
}
