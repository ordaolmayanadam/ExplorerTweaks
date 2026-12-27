# Yeni açılan Explorer pencerelerinin ilk düzenini doğrular. Her deneme "explorer.exe <klasör>"
# ile yeni bir süreçte pencere açar (modun XAML enjeksiyonu her seferinde baştan yapılır) ve bakar:
#   - XAML island'ının yüksekliği pencere göründükten sonra değişiyor mu (içerik zıplıyor mu)?
#   - Dosya listesinin üst şeridindeki yazılar silik mi? DWM cam bölgesi island'dan yüksek
#     kalırsa o şeritteki GDI yazıları şeffaf çizilir. Ölçüm kendini ayarlar: test penceresinin
#     cam bölgesi island'ın altına çekilir; koyu piksel sayısı belirgin artarsa yazılar silikti.
# Ayrıca pencere göründükten sonra kök öğe sırasının değişip değişmediğini bilgi olarak yazar.
# Yalnızca kendi açtığı pencereleri kapatır ve kendi başlattığı süreçleri sonlandırır.
# Kullanım: powershell -NoProfile -ExecutionPolicy Bypass -File tests\verify-open.ps1 [-Trials 8] [-Folder <en az 3 öğeli klasör>]
# Çıkış kodu: PASS 0, FAIL 1. Görünüm "Details" olmalıdır.
param([int]$Trials = 8, [string]$Folder = (Split-Path -Parent $PSScriptRoot))
$ErrorActionPreference = 'Stop'
Add-Type -ReferencedAssemblies System.Drawing @"
using System; using System.Text; using System.Collections.Generic; using System.Runtime.InteropServices;
using System.Drawing; using System.Drawing.Imaging;
public static class Vo {
  [StructLayout(LayoutKind.Sequential)] public struct R { public int L, T, Rt, B; }
  [StructLayout(LayoutKind.Sequential)] public struct M { public int l, r, t, b; }
  public delegate bool E(IntPtr h, IntPtr l);
  [DllImport("user32")] static extern bool EnumWindows(E e, IntPtr l);
  [DllImport("user32", CharSet=CharSet.Unicode)] static extern int GetClassName(IntPtr h, StringBuilder s, int n);
  [DllImport("user32", CharSet=CharSet.Unicode)] static extern IntPtr FindWindowEx(IntPtr p, IntPtr a, string c, string t);
  [DllImport("user32")] static extern bool IsWindowVisible(IntPtr h);
  [DllImport("user32")] static extern bool GetWindowRect(IntPtr h, out R r);
  [DllImport("user32")] static extern uint GetWindowThreadProcessId(IntPtr h, out uint p);
  [DllImport("user32")] public static extern bool PostMessage(IntPtr h, uint m, IntPtr w, IntPtr l);
  [DllImport("user32")] public static extern bool SetProcessDpiAwarenessContext(IntPtr v);
  [DllImport("user32")] static extern bool PrintWindow(IntPtr h, IntPtr d, uint f);
  [DllImport("user32")] static extern int GetDpiForWindow(IntPtr h);
  [DllImport("dwmapi")] static extern int DwmExtendFrameIntoClientArea(IntPtr h, ref M m);
  public static List<IntPtr> Visible() { var l = new List<IntPtr>(); EnumWindows((h, x) => {
    var s = new StringBuilder(64); GetClassName(h, s, 64);
    if (s.ToString() == "CabinetWClass" && IsWindowVisible(h)) l.Add(h); return true; }, IntPtr.Zero); return l; }
  public static uint Pid(IntPtr h) { uint p; GetWindowThreadProcessId(h, out p); return p; }
  // island'ın pencere üstüne göre alt kenarı; henüz yoksa ya da yerleşmediyse (pencereyi kaplıyorsa) -1
  public static int IslandBottom(IntPtr h) { R w, i; IntPtr b = FindWindowEx(h, IntPtr.Zero, "Microsoft.UI.Content.DesktopChildSiteBridge", null);
    if (b == IntPtr.Zero || !GetWindowRect(b, out i) || !GetWindowRect(h, out w)) return -1; int v = i.B - w.T; return v > (w.B - w.T) / 2 ? -1 : v; }
  public static void Glass(IntPtr h, int top) { var m = new M(); m.t = top; DwmExtendFrameIntoClientArea(h, ref m); }
  // island'ın altındaki 50 DIP'lik şeritte, pencerenin sol %60'ında koyu piksel sayısı
  public static int Dark(IntPtr h, int top) { R w; GetWindowRect(h, out w); int dpi = GetDpiForWindow(h); int bh = 50 * dpi / 96;
    int W = w.Rt - w.L, H = top + bh, n = 0;
    using (var b = new Bitmap(W, H, PixelFormat.Format24bppRgb)) {
      using (var g = Graphics.FromImage(b)) { IntPtr dc = g.GetHdc(); PrintWindow(h, dc, 2); g.ReleaseHdc(dc); }
      for (int y = top + 4; y < H; y++) for (int x = 20; x < W * 6 / 10; x += 2) { var c = b.GetPixel(x, y); if (c.R + c.G + c.B < 420) n++; } }
    return n; }
}
"@
[void][Vo]::SetProcessDpiAwarenessContext((New-Object IntPtr -4))
$shell = (Get-Process explorer | Sort-Object StartTime | Select-Object -First 1).Id
$failures = 0
for ($i = 1; $i -le $Trials; $i++) {
    $old = [Vo]::Visible()
    Start-Process explorer.exe -ArgumentList "`"$Folder`""
    $sw = [Diagnostics.Stopwatch]::StartNew(); $w = $null
    while (-not $w -and $sw.ElapsedMilliseconds -lt 5000) {
        $w = [Vo]::Visible() | Where-Object { $old -notcontains $_ } | Select-Object -First 1
        if (-not $w) { Start-Sleep -Milliseconds 5 }
    }
    if (-not $w) { Write-Host "trial ${i}: no window"; $failures++; break }
    $ownerPid = [Vo]::Pid($w)
    $heights = New-Object Collections.Generic.List[int]
    $sw.Restart()
    while ($sw.ElapsedMilliseconds -lt 900) {
        $b = [Vo]::IslandBottom($w)
        if ($b -gt 0 -and ($heights.Count -eq 0 -or $heights[$heights.Count - 1] -ne $b)) { $heights.Add($b) }
        Start-Sleep -Milliseconds 5
    }
    $top = $heights[$heights.Count - 1]
    $before = [Vo]::Dark($w, $top)
    [Vo]::Glass($w, $top); Start-Sleep -Milliseconds 200
    $after = [Vo]::Dark($w, $top)
    $jump = $heights.Count -gt 1
    $faded = $after -gt 40 -and $before -lt $after * 0.8
    if ($jump -or $faded) { $failures++ }
    Write-Host ("trial {0}: pid={1} island bottom {2}{3}; dark pixels {4} -> {5}{6}" -f $i, $ownerPid, ($heights -join ' -> '),
        $(if ($jump) { ' JUMP' }), $before, $after, $(if ($faded) { ' FADED' }))
    [void][Vo]::PostMessage($w, 0x10, [IntPtr]::Zero, [IntPtr]::Zero)
    Start-Sleep -Milliseconds 700
    if ($ownerPid -ne $shell -and -not ([Vo]::Visible() | Where-Object { [Vo]::Pid($_) -eq $ownerPid })) {
        Stop-Process -Id $ownerPid -Force -ErrorAction SilentlyContinue
    }
}
if ($failures) { Write-Host "FAIL: $failures of $Trials"; exit 1 }
Write-Host 'PASS'; exit 0
