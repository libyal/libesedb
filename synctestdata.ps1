# Script that synchronizes the local test data

$TestsInputDirectory = "tests\input"
$TestSet = "public"
$TestFiles = "Windows.edb"

$ExitSuccess = 0
$ExitFailure = 1

If (-Not (Test-Path ${TestsInputDirectory}))
{
	New-Item -Name ${TestsInputDirectory} -ItemType "directory" | Out-Null
}
If (-Not (Test-Path "${TestsInputDirectory}\${TestSet}"))
{
	New-Item -Name "${TestsInputDirectory}\${TestSet}" -ItemType "directory" | Out-Null
}
$MaxAttempts = 3
$RetryDelay = 5
$ProgressPreference = 'SilentlyContinue'

ForEach ($TestFile in ${TestFiles} -split " ")
{
	$UrlTestFile = [System.Uri]::EscapeDataString("${TestFile}")
	$Url = "https://raw.githubusercontent.com/log2timeline/plaso/refs/heads/main/test_data/${UrlTestFile}"
	$DestinationFile = "${TestsInputDirectory}\${TestSet}\${TestFile}"
	$Downloaded = $False

	For ($Attempt = 1; ${Attempt} -le ${MaxAttempts}; $Attempt++)
	{
		If (Test-Path ${DestinationFile})
		{
			Remove-Item -Path ${DestinationFile} -Force
		}
		Try
		{
			Invoke-WebRequest -Uri ${Url} -OutFile ${DestinationFile} -ErrorAction Stop

			If (Test-Path ${DestinationFile})
			{
				$Downloaded = $True
			}
		}
		Catch
		{
			Write-Warning "Attempt ${Attempt} of ${MaxAttempts} failed: $_"

			If (Test-Path ${DestinationFile})
			{
				Remove-Item -Path ${DestinationFile} -Force
			}
		}
		If (${Downloaded})
		{
			Break
		}
		If (${Attempt} -lt ${MaxAttempts})
		{
			Write-Warning "Unable to download: ${Url}, retrying in ${RetryDelay} seconds..."

			Start-Sleep -Seconds ${RetryDelay}
		}
	}
	If (-Not ${Downloaded})
	{
		Write-Error "Unable to download: ${Url} after ${MaxAttempts} attempts."

		Exit ${ExitFailure}
	}
}

Exit ${ExitSuccess}
