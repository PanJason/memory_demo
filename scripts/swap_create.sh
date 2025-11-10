#!/usr/bin/env bash
set -euo pipefail

SWAPFILE="${1:-/swapfile}"
SIZE_GB="${2:-8}"

if [[ "${EUID:-$(id -u)}" -ne 0 ]]; then
  echo "This script must be run as root." >&2
  exit 1
fi

if grep -qE "[[:space:]]${SWAPFILE}[[:space:]]" /proc/swaps; then
  echo "Swapfile ${SWAPFILE} is already active."
  exit 0
fi

if [[ -e "${SWAPFILE}" ]]; then
  echo "File ${SWAPFILE} already exists but is not active as swap. Aborting to avoid clobbering." >&2
  exit 1
fi

echo "Creating ${SIZE_GB}G swapfile at ${SWAPFILE}..."
fallocate -l "${SIZE_GB}G" "${SWAPFILE}" 2>/dev/null || dd if=/dev/zero of="${SWAPFILE}" bs=1G count="${SIZE_GB}" status=progress

chmod 600 "${SWAPFILE}"
mkswap "${SWAPFILE}"
swapon "${SWAPFILE}"

echo "Swap ${SWAPFILE} enabled. To make it persistent add the following line to /etc/fstab:"
echo "${SWAPFILE} none swap sw 0 0"
