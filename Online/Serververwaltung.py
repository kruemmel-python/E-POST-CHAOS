"""Lokaler Spielserver mit Tk-Oberfläche. Start mit python Serververwaltung.py."""
import asyncio
import ctypes
import ipaddress
from pathlib import Path
import tempfile
import tkinter as tk
from tkinter import ttk, messagebox

import Server


def labels(core, group):
    name = core.lib.epc_label
    name.argtypes = [ctypes.c_int, ctypes.c_int]
    name.restype = ctypes.c_char_p
    result = []
    for index in range(256):
        text = name(group, index)
        if not text:
            break
        result.append(f"{index:02}   {text.decode('utf-8')}")
    return result


class Console:
    def __init__(self, root, folder):
        self.root, self.folder = root, folder
        self.closing = False
        self.room = self.task = None
        self.members = {}
        root.title("E-POST CHAOS   /   Serververwaltung")
        root.minsize(750, 590)
        root.protocol("WM_DELETE_WINDOW", self.close)
        panel = ttk.Frame(root, padding=18)
        panel.pack(fill="both", expand=True)
        panel.columnconfigure(1, weight=1)
        panel.columnconfigure(3, weight=1)
        panel.rowconfigure(8, weight=1)
        self.status = tk.StringVar(value="Lokal  ·  Server gestoppt")
        ttk.Label(panel, text="E-POST CHAOS    /    Spielserver", font=("Segoe UI", 18, "bold")).grid(
            row=0, column=0, columnspan=4, sticky="w", pady=(0, 10))
        core = Server.Core(Server.HERE / Server.NAME)
        self.fields = {}
        settings = [
            ("modus", "Spielmodus", labels(core, 0), 0), ("arena", "Arena", labels(core, 1), 0),
            ("ki", "KI", labels(core, 2), 1), ("minimum", "Mindestbesetzung", range(1, 9), 1),
            ("leben", "Leben", range(1, 10), 3), ("sekunden", "Sekunden", range(30, 181, 10), 90),
            ("wartezeit", "Countdown", range(2, 121), 12), ("zuschauer", "Tribünenplätze", range(25), 24)]
        for i, (name, title, values, start) in enumerate(settings):
            col, row = i % 2 * 2, i // 2 + 1
            ttk.Label(panel, text=title).grid(row=row, column=col, sticky="w", padx=(0, 9), pady=4)
            combo = ttk.Combobox(panel, values=list(values), width=27, state="readonly")
            combo.current(start if i < 3 else list(values).index(start))
            combo.grid(row=row, column=col + 1, sticky="ew", padx=(0, 14))
            self.fields[name] = combo
        self.address = tk.StringVar(value="127.0.0.1")
        ttk.Label(panel, text="Lokale IPv4").grid(row=5, column=0, sticky="w")
        self.bind = ttk.Entry(panel, textvariable=self.address)
        self.bind.grid(row=5, column=1, sticky="ew", padx=(0, 14), pady=4)
        ttk.Label(panel, text="TCP 47931   ·   127.0.0.1 bleibt privat").grid(row=5, column=2, columnspan=2, sticky="w")
        self.flags = {}
        strip = ttk.Frame(panel)
        strip.grid(row=6, column=0, columnspan=4, sticky="w", pady=8)
        for key, title in (("acht","Großkampf"),("bereit","Bereitpflicht"),("tribuene","Tribünenchat"),
                           ("nachruecken","Nachrücken"),("lan","Im LAN anzeigen")):
            var = tk.BooleanVar()
            box = ttk.Checkbutton(strip, text=title, variable=var)
            box.pack(side="left", padx=(0, 14))
            self.flags[key] = (var, box)
        ttk.Label(panel, textvariable=self.status, font=("Segoe UI", 11, "bold")).grid(
            row=7, column=0, columnspan=4, sticky="w", pady=6)
        self.table = ttk.Treeview(panel, show="headings", columns=("slot","name","ping","status","voice"), height=8)
        for key, title in zip(self.table["columns"], ["Platz","Name","Ping","Bereitschaft","Sprachchat"]):
            self.table.heading(key, text=title)
            self.table.column(key, width=145 if key=="name" else 115)
        self.table.grid(row=8, column=0, columnspan=4, sticky="nsew")
        scroll = ttk.Scrollbar(panel, orient="vertical", command=self.table.yview)
        scroll.grid(row=8, column=4, sticky="ns")
        self.table.configure(yscrollcommand=scroll.set)
        actions = ttk.Frame(panel)
        actions.grid(row=9, column=0, columnspan=4, sticky="w", pady=(12, 0))
        self.start_button = ttk.Button(actions, text="Starten", command=self.toggle)
        self.start_button.pack(side="left", padx=(0, 12))
        for label, fn in (("Einladung kopieren",self.copy),("Stumm / Ton", self.mute),("Platz trennen",self.disconnect)):
            ttk.Button(actions, text=label, command=fn).pack(side="left", padx=(0, 12))

    def close(self):
        self.closing = True
        if self.task:
            self.task.cancel()

    def toggle(self):
        if self.task:
            self.task.cancel()
            return
        args = Server.options().parse_args([])
        for key, widget in self.fields.items():
            setattr(args, key, int(widget.get().split()[0]))
        for key, (var, _) in self.flags.items():
            setattr(args, key, var.get())
        try:
            args.bind = ipaddress.IPv4Address(self.address.get().strip())
            if args.lan and args.bind.is_loopback:
                raise ValueError("Für LAN die lokale IPv4 der Netzwerkkarte eintragen.")
            if args.bind.is_multicast or not int(args.bind):
                raise ValueError("Bitte eine einzelne lokale Adresse verwenden.")
        except ValueError as exc:
            self.status.set(str(exc))
            return
        args.einladung = self.folder / "Einladung.txt"
        self.status.set("Server startet …")
        self.task = asyncio.create_task(Server.serve(args, self.ready))
        self.start_button.configure(text="Stoppen")
        for control in [*self.fields.values(), self.bind, *(box for _, box in self.flags.values())]:
            control.configure(state="disabled")

    def ready(self, room):
        self.room = room

    def copy(self):
        if self.room:
            self.root.clipboard_clear()
            self.root.clipboard_append(self.room.args.einladung.read_text("ascii"))

    def selected(self):
        selection = self.table.selection()
        if selection and self.room:
            peer = self.members.get(selection[0])
            if peer and self.room.peers.get(peer.id) is peer:
                return peer

    def mute(self):
        peer = self.selected()
        if peer:
            peer.muted = not peer.muted

    def disconnect(self):
        peer = self.selected()
        if peer:
            peer.active = False
            peer.send(b"!")
            peer.writer.close()

    def refresh(self):
        if self.task and self.task.done():
            error = None if self.task.cancelled() else self.task.exception()
            self.room = self.task = None
            self.start_button.configure(text="Starten")
            self.status.set(f"Start oder Betrieb fehlgeschlagen  ·  {error}" if error else "Server gestoppt")
            self.bind.configure(state="normal")
            for control in self.fields.values():
                control.configure(state="readonly")
            for _, control in self.flags.values():
                control.configure(state="normal")
        current = {}
        if self.room:
            room = self.room
            phase = {0:"Lobby",1:"Im Spiel",3:"Ergebnis"}.get(room.phase, "Aktiv")
            count = sum(i in room.players for i in room.peers)
            self.status.set(f"{phase}   ·   {count}/{len(room.players)} Spieler   ·   "
                            f"{len(room.peers)-count}/{room.args.zuschauer} Zuschauer   ·   {room.args.bind}")
            for idx in Server.WORLD:
                peer = room.peers.get(idx)
                if not peer:
                    continue
                key = str(idx)
                current[key] = peer
                slot = f"P{Server.MASS.index(idx)+1}" if idx in Server.MASS else f"T{Server.WATCHERS.index(idx)+1}"
                values = (slot,peer.nick.decode("utf8", "replace"),f"{peer.ping} ms" if peer.ping else "–",
                          "Bereit" if peer.ready else "–", "Stumm" if peer.muted else "An")
                if key in self.members:
                    self.table.item(key, values=values)
                else:
                    self.table.insert("", "end", iid=key, values=values)
        for key in self.members.keys() - current.keys():
            self.table.delete(key)
        self.members = current

    async def run(self):
        frame = 0
        try:
            while not self.closing:
                if frame % 8 == 0:
                    self.refresh()
                self.root.update()
                frame += 1
                await asyncio.sleep(.025)
        finally:
            if self.task:
                self.task.cancel()
                await asyncio.gather(self.task, return_exceptions=True)


if __name__ == "__main__":
    root = tk.Tk()
    try:
        with tempfile.TemporaryDirectory() as folder:
            asyncio.run(Console(root, Path(folder)).run())
    except (OSError, RuntimeError) as err:
        messagebox.showerror("Spielserver", str(err))
    finally:
        root.destroy()
