import { execFileSync } from "node:child_process";
console.log(execFileSync("spot32", ["request", ...process.argv.slice(2)], { encoding: "utf8" }));
