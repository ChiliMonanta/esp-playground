# Reads OTA_PASSWORD from include/secrets.h so that the password is kept in one place.
import re
from pathlib import Path

Import("env")

secrets = Path(env.subst("$PROJECT_DIR")) / "include" / "secrets.h"
if secrets.exists():
    match = re.search(r'^\s*#define\s+OTA_PASSWORD\s+"([^"]*)"', secrets.read_text(), re.M)
    if match:
        env.Append(UPLOADERFLAGS=["--auth=" + match.group(1)])
