import os
from typing import Any
import sys

class Target:
    cmd: list[str]
    deps: list[str]
    help: list[str]
    def __init__(self, commands: list[str], deps: list[str], help: list[str]):
        self.cmd = commands
        self.deps = deps
        self.help = help

class Build:
    help_pad = 0
    env: dict[str, Any] = {}
    targets: dict[str, Target] = {}

    def __getitem__(self, key: str):
        return self.env[key]
    def __setitem__(self, key: str, val):
        self.env[key] = val

    def target(self, name: str, commands: list[str], dependencies: list[str] = [], desc: list[str] = []):
        self.targets[name] = Target(commands, dependencies, desc)
        if len(name) > self.help_pad:
            self.help_pad = len(name)

    def help(self):
        for target in self.targets:
            # help format "  %target%  - description"
            #             "              line 2"
            print("  " + target, end="")
            if self.help_pad != len(target):
                print(" " * (self.help_pad - len(target)), end="")
            if self.targets[target].help != []:
                print("  - ", end="")
                for i in self.targets[target].help:
                    print(i)
                    print("      " + (" " * self.help_pad), end="")
            print()

    def run_instructions(self, command: str):
        full_cmd = ""
        for i in self.targets[command].cmd:
            if i.endswith("\\"):
                full_cmd += i[:-1]
            elif full_cmd  != "":
                if full_cmd[0] != "@":
                    print(full_cmd)
                os.system(full_cmd if full_cmd[0] != "@" else full_cmd[1:])
                full_cmd = ""
            else:
                if i[0] != "@":
                    print(i)
                os.system(i if i[0] != "@" else i[1:])

    def updated(self, command: str, dep_run = False):
        if not os.path.exists(command):
            return False
        stat_buf = os.stat(command)
        result = True
        for i in self.targets[command].deps:
            if os.stat(i).st_mtime > stat_buf.st_mtime and i not in self.targets:
                result = False
            if os.stat(i).st_mtime > stat_buf.st_mtime:
                self.updated(command, True)
                result = False

        if dep_run and not result:
            self.run_instructions(command)

        return result

    def run_command(self, command: str):
        if command not in self.targets:
            print(f"No rule for '{command}'")
        elif not self.updated(command):
            self.run_instructions(command)
        else:
            print(f"pybuild: Target '{command}' is already up to date")


    def run(self):
        args: list[str] = []
        if sys.argv.__len__() < 2:
            args.append(list(self.targets.keys())[0])
        else:
            args = sys.argv[1:]

        if args[0] == "help":
            self.help()
            return
        command: list[str] = []
        for arg in args:
            if "=" in arg:
                self.env[arg.split("=")[0]] = arg.split("=")[1]
            else:
                command.append(arg)

        for i in command:
            self.run_command(i)

