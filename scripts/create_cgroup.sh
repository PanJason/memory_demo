#!/usr/bin/env bash
set -euo pipefail

CGROUP_ROOT="${CGROUP_ROOT:-/sys/fs/cgroup}"
CGROUP_NAME="${1:-demo}"
MEM_HIGH="${2:-4G}"
MEM_MAX="${3:-8G}"

if [[ "${EUID:-$(id -u)}" -ne 0 ]]; then
  echo "This script must be run as root." >&2
  exit 1
fi

if [[ ! -f "${CGROUP_ROOT}/cgroup.controllers" ]]; then
  echo "cgroup v2 mount not found at ${CGROUP_ROOT}." >&2
  exit 1
fi

CGROUP_PATH="${CGROUP_ROOT%/}/${CGROUP_NAME}"
PARENT_DIR="$(dirname "${CGROUP_PATH}")"

mkdir -p "${CGROUP_PATH}"

if ! grep -qw memory "${PARENT_DIR}/cgroup.controllers"; then
  echo "Memory controller not available under ${PARENT_DIR}." >&2
  exit 1
fi

if ! grep -qw memory "${PARENT_DIR}/cgroup.subtree_control"; then
  echo "+memory" > "${PARENT_DIR}/cgroup.subtree_control"
fi

echo "${MEM_HIGH}" > "${CGROUP_PATH}/memory.high"
echo "${MEM_MAX}" > "${CGROUP_PATH}/memory.max"

echo "Created cgroup ${CGROUP_PATH} with memory.high=${MEM_HIGH} and memory.max=${MEM_MAX}"
