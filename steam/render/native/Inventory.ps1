param([Parameter(Mandatory)][string]$GameDir)
$ErrorActionPreference='Stop'
$game=(Resolve-Path -LiteralPath $GameDir).Path
$dir=$PSScriptRoot
$rows=Import-Csv "$dir/../../steam/render/movie-fields.csv" | Sort-Object {[int]$_.pictures} -Descending
if($rows.Count -ne 616){throw 'Incomplete DVD inventory'}
foreach($i in 0..5){$(for($j=$i;$j -lt $rows.Count;$j+=6){$rows[$j]}) |Export-Csv "$dir/list$i.csv" -NoTypeInformation -UseQuotes Never}
$results=0..5|ForEach-Object -Parallel {
  $dir=$using:dir
  $result=& "$dir/native/build/NativeTest.exe" $using:game "$dir/list$_.csv" 2>&1
  $result | Set-Content "$dir/group$_.log"
  # Per-clip checks may print diagnostics before the final inventory line.
  if($LASTEXITCODE -or !($result) -or @($result)[-1] -notmatch '^(\d+) movies, (\d+) pictures, (\d+) surround, (\d+) pack repairs, (\d+) concealed audio frames$'){throw "Group $_ failed $result"}
  [pscustomobject]@{Movies=[int]$Matches[1];Frames=[int]$Matches[2];Surround=[int]$Matches[3];Repairs=[int]$Matches[4];Gaps=[int]$Matches[5]}
} -ThrottleLimit 6
if (@($results).Count -ne 6) { throw "Incomplete movie inventory" }
$results |Export-Csv "$dir/inventory-results.csv" -NoTypeInformation
$expected=@{Movies=616;Frames=398826;Surround=15;Repairs=2;Gaps=7}
foreach($key in $expected.Keys){
 $count=($results|Measure-Object $key -Sum).Sum
 Write-Host "$key $count"
 if($expected[$key] -ne $count){throw "Mismatch for $key"}
}
