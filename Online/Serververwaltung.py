"""Lokaler Spielserver mit Tk-Oberfläche. Start mit python Serververwaltung.py."""
import asyncio
import ctypes
import ipaddress
from pathlib import Path
import tempfile
import tkinter as tk
from tkinter import ttk, messagebox

import Server
import Sprachen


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
        self.tr = Sprachen.Text(Sprachen.system())
        root.minsize(750, 590)
        root.protocol("WM_DELETE_WINDOW", self.close)
        panel = ttk.Frame(root, padding=18)
        panel.pack(fill="both", expand=True)
        panel.columnconfigure(1, weight=1)
        panel.columnconfigure(3, weight=1)
        panel.rowconfigure(8, weight=1)
        self.status = tk.StringVar()
        self.status_key = "Lokal  ·  Server gestoppt"
        ttk.Label(panel, text="E-POST CHAOS    /    Spielserver", font=("Segoe UI", 18, "bold")).grid(
            row=0, column=0, columnspan=3, sticky="w", pady=(0, 10))
        core = Server.Core(Server.HERE / Server.NAME)
        self.fields = {}
        self.option_labels = {}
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
            if i < 3:
                self.option_labels[name] = values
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
        self.column_titles = ["Platz","Name","Ping","Bereitschaft","Sprachchat"]
        for key, title in zip(self.table["columns"], self.column_titles):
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

        self.texts = {}
        for group in (panel, strip, actions):
            for widget in group.winfo_children():
                if widget is self.start_button or not isinstance(widget, (ttk.Label,ttk.Checkbutton,ttk.Button)):
                    continue
                if not isinstance(widget, ttk.Label) or not widget.cget("textvariable"):
                    self.texts[widget] = widget.cget("text")
        self.languages = ttk.Combobox(panel, values=list(Sprachen.NAMES.values()), width=23, state="readonly")
        self.languages.current(list(Sprachen.NAMES).index(self.tr.tag))
        self.languages.grid(row=0, column=3, sticky="e", padx=(0,14), pady=(0,10))
        self.languages.bind("<<ComboboxSelected>>", self.localize)
        self.localize()

    def status_message(self, text):
        self.status_key = text
        self.status.set(self.tr(text))

    def localize(self, event=None):
        self.tr = tr = Sprachen.Text(list(Sprachen.NAMES)[self.languages.current()])
        self.root.title(tr("E-POST CHAOS   /   Serververwaltung"))
        for widget, title in self.texts.items():
            widget.configure(text=tr(title))
        for key, title in zip(self.table["columns"], self.column_titles):
            self.table.heading(key, text=tr(title))
        for name, labels_de in self.option_labels.items():
            box = self.fields[name]
            previous = box.current()
            box.configure(values=[label[:5]+tr(label[5:]) for label in labels_de])
            box.current(previous)
        self.start_button.configure(text=tr("Stoppen" if self.task else "Starten"))
        self.status_message(self.status_key)
        self.refresh()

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
            self.status_message("Ungültige IPv4-Adresse" if isinstance(exc, ipaddress.AddressValueError) else str(exc))
            return
        args.einladung = self.folder / "Einladung.txt"
        self.status_message("Server startet …")
        self.task = asyncio.create_task(Server.serve(args, self.ready))
        self.start_button.configure(text=self.tr("Stoppen"))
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
            self.start_button.configure(text=self.tr("Starten"))
            self.status_message("Start oder Betrieb fehlgeschlagen" if error else "Server gestoppt")
            if error:
                self.status.set(self.status.get()+"  ·  "+self.tr(str(error)))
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
            self.status.set(f"{self.tr(phase)}   ·   {count}/{len(room.players)} {self.tr('Spieler')}   ·   "
                            f"{len(room.peers)-count}/{room.args.zuschauer} {self.tr('Zuschauer')}   ·   {room.args.bind}")
            for idx in Server.WORLD:
                peer = room.peers.get(idx)
                if not peer:
                    continue
                key = str(idx)
                current[key] = peer
                slot = f"P{Server.MASS.index(idx)+1}" if idx in Server.MASS else f"T{Server.WATCHERS.index(idx)+1}"
                values = (slot,peer.nick.decode("utf8", "replace"),f"{peer.ping} ms" if peer.ping else "–",
                          self.tr("Bereit") if peer.ready else "–", self.tr("Stumm" if peer.muted else "An"))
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
        tr = Sprachen.Text(Sprachen.system())
        messagebox.showerror(tr("Spielserver"), tr(str(err)))
    finally:
        root.destroy()
