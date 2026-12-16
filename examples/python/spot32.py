"""Call the spot32 CLI from Python."""
import subprocess, sys
print(subprocess.check_output(["spot32", "request", "search", " ".join(sys.argv[1:]) or "Reznik"], text=True))
