#!/usr/bin/env bash
# Flash build/flow_sensor.uf2 through the Windows-visible RPI-RP2 volume.
# WSL2 does not expose USB devices to picotool unless usbipd attaches them,
# but the BOOTSEL mass-storage drive is accessible from Windows.
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

if [[ -f "$ROOT/build/flow_sensor.uf2" ]]; then
    UF2="$ROOT/build/flow_sensor.uf2"
elif [[ -f "$ROOT/firmware/flow_sensor.uf2" ]]; then
    UF2="$ROOT/firmware/flow_sensor.uf2"
else
    echo "Missing build/flow_sensor.uf2 or firmware/flow_sensor.uf2 - build the project first." >&2
    exit 1
fi

echo "Waiting for RPI-RP2 (hold BOOTSEL while plugging the Pico in)..."
while true; do
    drive="$(powershell.exe -NoProfile -Command \
        "(Get-CimInstance Win32_LogicalDisk | Where-Object { \$_.VolumeName -eq 'RPI-RP2' } | Select-Object -First 1 -ExpandProperty DeviceID)" \
        2>/dev/null | tr -d '\r\n\0')"

    if [[ -n "$drive" ]]; then
        win_uf2="$(wslpath -w "$UF2")"
        powershell.exe -NoProfile -Command \
            "Copy-Item -LiteralPath '$win_uf2' -Destination '${drive}\\' -Force"
        echo "Flashed to ${drive} - the Pico is rebooting."
        exit 0
    fi

    sleep 0.5
done
