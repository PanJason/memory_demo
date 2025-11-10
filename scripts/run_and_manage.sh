#!/usr/bin/env bash
set -euo pipefail

CGROUP_ROOT="${CGROUP_ROOT:-/sys/fs/cgroup}"
CGROUP_NAME="${CGROUP_NAME:-demo}"

if [[ "${EUID:-$(id -u)}" -ne 0 ]]; then
  echo "This script must be run as root." >&2
  exit 1
fi

if [[ $# -lt 1 ]]; then
  echo "Usage: $0 <binary> [args...]" >&2
  exit 1
fi

CGROUP_PATH="${CGROUP_ROOT%/}/${CGROUP_NAME}"

if [[ ! -d "${CGROUP_PATH}" ]]; then
  echo "Required cgroup ${CGROUP_PATH} does not exist. Create it first." >&2
  exit 1
fi

CMD=("$@")

"${CMD[@]}" &
PID=$!

if ! kill -0 "${PID}" 2>/dev/null; then
  wait "${PID}" || true
  echo "Process failed to start." >&2
  exit 1
fi

echo "${PID}" > "${CGROUP_PATH}/cgroup.procs"
wait "${PID}"
