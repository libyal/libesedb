#!/bin/sh
# Script that synchronizes the local test data

TESTS_INPUT_DIRECTORY="tests/input"
TEST_SET="public"
TEST_FILES="Windows.edb"

mkdir -p "${TESTS_INPUT_DIRECTORY}/${TEST_SET}"

for TEST_FILE in ${TEST_FILES}
do
	URL="https://raw.githubusercontent.com/log2timeline/plaso/refs/heads/main/test_data/${TEST_FILE}"

	FILE="${TESTS_INPUT_DIRECTORY}/${TEST_SET}/${TEST_FILE}"

	if ! curl -L -f -sS --retry 2 --retry-delay 5 -o "${FILE}" "${URL}" || test ! -f "${FILE}";
	then
		rm -f "${FILE}"

		echo "Unable to download: ${URL}"
		exit 1
	fi
done
