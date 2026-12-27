# Kabuk yenileme bildirimlerinden sonra sol menüde fazladan öğe kalmadığını doğrular. Explorer,
# yeniden sıralanmış ağacı güncellerken This PC'yi ikinci kez ya da gizli Home'u ekleyebilir;
# mod bunları kaldırmalı ve en üstteki öğenin üstünde ayraç bırakmamalıdır. Betik kendi penceresini açar, masaüstü ve Home için
# SHCNE_UPDATEDIR gönderir (hiçbir ayarı değiştirmez), her yenilemeden sonra kök çocuklarını
# başlangıçtakiyle karşılaştırır ve kendi açtığı pencereyi / süreci kapatır.
# Kullanım: powershell -NoProfile -ExecutionPolicy Bypass -File tests\verify-refresh.ps1 [-Folder <klasör>] [-SettleMs 700]
# Çıkış kodu: PASS 0, FAIL 1.
param([string]$Folder = (Split-Path -Parent $PSScriptRoot), [int]$SettleMs = 700)
$ErrorActionPreference = 'Stop'
Add-Type @"
using System; using System.Text; using System.Collections.Generic; using System.Runtime.InteropServices;
public static class Vr {
  delegate bool E(IntPtr h, IntPtr l);
  [DllImport("user32")] static extern bool EnumChildWindows(IntPtr p, E e, IntPtr l);
  [DllImport("user32", CharSet=CharSet.Unicode)] static extern int GetClassName(IntPtr h, StringBuilder s, int n);
  [DllImport("user32")] static extern IntPtr GetParent(IntPtr h);
  [DllImport("user32")] static extern IntPtr SendMessage(IntPtr h, uint m, IntPtr w, IntPtr l);
  [DllImport("user32")] public static extern uint GetWindowThreadProcessId(IntPtr h, out uint p);
  [DllImport("kernel32")] static extern IntPtr OpenProcess(uint a, bool i, uint p);
  [DllImport("kernel32")] static extern bool CloseHandle(IntPtr h);
  [DllImport("kernel32")] static extern IntPtr VirtualAllocEx(IntPtr p, IntPtr a, IntPtr n, uint t, uint r);
  [DllImport("kernel32")] static extern bool VirtualFreeEx(IntPtr p, IntPtr a, IntPtr n, uint t);
  [DllImport("kernel32")] static extern bool WriteProcessMemory(IntPtr p, IntPtr a, byte[] b, IntPtr n, IntPtr w);
  [DllImport("kernel32")] static extern bool ReadProcessMemory(IntPtr p, IntPtr a, byte[] b, IntPtr n, IntPtr w);
  [DllImport("shell32", CharSet=CharSet.Unicode)] static extern int SHParseDisplayName(string n, IntPtr b, out IntPtr p, uint a, out uint o);
  [DllImport("shell32")] static extern void SHChangeNotify(int e, uint f, IntPtr a, IntPtr b);
  static string C(IntPtr h) { var s = new StringBuilder(64); GetClassName(h, s, 64); return s.ToString(); }
  // Kök çocuklarının metinleri, sırayla
  public static List<string> Items(IntPtr w) { var l = new List<string>(); EnumChildWindows(w, (h, x) => {
    if (C(h) != "SysTreeView32" || C(GetParent(h)) != "NamespaceTreeControl") return true;
    uint pid; GetWindowThreadProcessId(h, out pid); IntPtr p = OpenProcess(0x38, false, pid);
    IntPtr m = VirtualAllocEx(p, IntPtr.Zero, (IntPtr)4096, 0x3000, 4);
    IntPtr root = SendMessage(h, 0x110A, IntPtr.Zero, IntPtr.Zero);
    for (IntPtr it = SendMessage(h, 0x110A, (IntPtr)4, root); it != IntPtr.Zero; it = SendMessage(h, 0x110A, (IntPtr)1, it)) {
      var b = new byte[56]; BitConverter.GetBytes(0x11u).CopyTo(b, 0); BitConverter.GetBytes(it.ToInt64()).CopyTo(b, 8);
      BitConverter.GetBytes(m.ToInt64() + 512).CopyTo(b, 24); BitConverter.GetBytes(260).CopyTo(b, 32);
      WriteProcessMemory(p, m, b, (IntPtr)56, IntPtr.Zero); SendMessage(h, 0x113E, IntPtr.Zero, m);
      var r = new byte[520]; ReadProcessMemory(p, (IntPtr)(m.ToInt64() + 512), r, (IntPtr)520, IntPtr.Zero);
      string t = Encoding.Unicode.GetString(r); int z = t.IndexOf('\0'); l.Add(z < 0 ? t : t.Substring(0, z)); }
    VirtualFreeEx(p, m, IntPtr.Zero, 0x8000); CloseHandle(p); return false; }, IntPtr.Zero); return l; }
  // İlk kök çocuğunun yükseklik katı; 2 ise üstünde ayraç boşluğu vardır
  public static int FirstIntegral(IntPtr w) { int v = 0; EnumChildWindows(w, (h, x) => {
    if (C(h) != "SysTreeView32" || C(GetParent(h)) != "NamespaceTreeControl") return true;
    uint pid; GetWindowThreadProcessId(h, out pid); IntPtr p = OpenProcess(0x38, false, pid);
    IntPtr m = VirtualAllocEx(p, IntPtr.Zero, (IntPtr)4096, 0x3000, 4);
    IntPtr it = SendMessage(h, 0x110A, (IntPtr)4, SendMessage(h, 0x110A, IntPtr.Zero, IntPtr.Zero));
    var b = new byte[80]; BitConverter.GetBytes(0x90u).CopyTo(b, 0); BitConverter.GetBytes(it.ToInt64()).CopyTo(b, 8);
    WriteProcessMemory(p, m, b, (IntPtr)80, IntPtr.Zero); SendMessage(h, 0x113E, IntPtr.Zero, m);
    ReadProcessMemory(p, m, b, (IntPtr)80, IntPtr.Zero); v = BitConverter.ToInt32(b, 56);
    VirtualFreeEx(p, m, IntPtr.Zero, 0x8000); CloseHandle(p); return false; }, IntPtr.Zero); return v; }
  // name boşsa masaüstü kökü
  public static void Refresh(string name) { IntPtr p; uint o;
    if (name == "") { p = Marshal.AllocCoTaskMem(2); Marshal.WriteInt16(p, 0); }
    else if (SHParseDisplayName(name, IntPtr.Zero, out p, 0, out o) != 0) throw new Exception("parse " + name);
    SHChangeNotify(0x1000, 0x1000, p, IntPtr.Zero); Marshal.FreeCoTaskMem(p); }
}
"@
$homeName = 'shell:::{f874310e-b6b7-47dc-bc84-b9e6b38f5903}'
$shell = New-Object -ComObject Shell.Application
$old = @($shell.Windows() | ForEach-Object { $_.HWND }); $oldPids = @((Get-Process explorer).Id)
Start-Process explorer.exe -ArgumentList "`"$Folder`""
$win = $null; $n = 0
while (-not $win -and $n++ -lt 50) { Start-Sleep -Milliseconds 100; $win = $shell.Windows() | Where-Object { $old -notcontains $_.HWND } | Select-Object -First 1 }
if (-not $win) { Write-Host 'FAIL: no window'; exit 1 }
$hwnd = [IntPtr][long]$win.HWND
Start-Sleep -Milliseconds 1500
$bad = 0
try {
    $base = [Vr]::Items($hwnd) -join ' | '
    Write-Host "start: $base"
    if (-not $base) { Write-Host 'FAIL: nav tree not found'; exit 1 }
    $i = 0
    foreach ($step in 'D', 'D', 'H', 'H', 'D', 'H', 'D', 'H', 'H', 'D', 'D', 'D', 'H', 'H', 'H', 'D') {
        $i++; [Vr]::Refresh($(if ($step -eq 'D') { '' } else { $homeName })); Start-Sleep -Milliseconds $SettleMs
        $now = [Vr]::Items($hwnd) -join ' | '
        $top = [Vr]::FirstIntegral($hwnd)
        if ($top -ne 1) { $now += "  [divider above first item: $top]" }
        if ($now -ne $base) { $bad++; Write-Host "step $i ($(if ($step -eq 'D') { 'Desktop' } else { 'Home' })): $now" }
    }
}
finally {
    $win.Quit(); Start-Sleep -Milliseconds 900
    Get-Process explorer | Where-Object { $oldPids -notcontains $_.Id -and $_.MainWindowHandle -eq 0 } | Stop-Process -Force -ErrorAction SilentlyContinue
}
if ($bad) { Write-Host "FAIL: nav items differed after $bad of $i refreshes"; exit 1 }
Write-Host "PASS ($i refreshes)"; exit 0
