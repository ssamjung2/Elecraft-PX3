/*
 * PX3 firmware reverse-engineering: Ghidra analysis script.
 * Copyright (C) 2026 KW9D <https://github.com/ssamjung2>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * This program is free software: you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the Free
 * Software Foundation, either version 3 of the License, or (at your option)
 * any later version. See the LICENSE file in this directory for the full text.
 */

import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import java.io.*;import java.util.*;
public class Px3Aux extends GhidraScript{
 public void run() throws Exception{
  AddressSpace s=currentProgram.getAddressFactory().getDefaultAddressSpace();
  Memory m=currentProgram.getMemory();
  long LO=0x7fc000L, HI=0x800000L;
  // first non-erased word
  long first=-1;
  for(long pc=LO;pc<HI;pc++){int v=m.getInt(s.getAddress(pc*2))&0xffffff; if(v!=0xffffff){first=pc;break;}}
  println("aux first-nonerased PA "+Long.toHexString(first));
  // LNK-prologue sweep for function starts
  int add=0;
  for(long pc=LO;pc<HI;pc+=1){Address a=s.getAddress(pc*2);int v;
    try{v=m.getInt(a);}catch(Exception e){continue;}
    if((v&0xffc000)==0xfa0000 && (v&1)==0 && getInstructionContaining(a)==null){
      if(disassemble(a)){createFunction(a,"aux_"+Long.toHexString(pc));add++;}}}
  // also force an entry at the first non-erased word and linear-disassemble the whole region
  if(first>=0) disassemble(s.getAddress(first*2));
  for(long pc=(first<0?LO:first);pc<HI;pc++){Address a=s.getAddress(pc*2);
    int v; try{v=m.getInt(a)&0xffffff;}catch(Exception e){continue;}
    if(v==0xffffff) continue;
    if(getInstructionContaining(a)==null) disassemble(a);}
  analyzeChanges(currentProgram);
  println("aux lnk-sweep added "+add);
  // dump listing + decomp for the aux range only
  PrintWriter l=new PrintWriter("/home/claude/px3/aux_listing.txt");
  PrintWriter c=new PrintWriter("/home/claude/px3/aux_decomp.c");
  PrintWriter f=new PrintWriter("/home/claude/px3/aux_funcs.tsv");
  Address lo=s.getAddress(LO*2), hi=s.getAddress((HI-1)*2);
  for(Instruction i: currentProgram.getListing().getInstructions(true)){
    Address a=i.getAddress(); if(a.compareTo(lo)>=0 && a.compareTo(hi)<=0) l.println(a+"\t"+i);}
  DecompInterface d=new DecompInterface(); d.openProgram(currentProgram); int n=0;
  for(Function x: currentProgram.getFunctionManager().getFunctions(true)){
    Address a=x.getEntryPoint(); if(a.compareTo(lo)<0||a.compareTo(hi)>0) continue; n++;
    StringBuilder cs=new StringBuilder();
    for(Function y:x.getCalledFunctions(monitor)) cs.append(y.getEntryPoint()).append(' ');
    f.println(x.getEntryPoint()+"\t"+x.getName()+"\t"+x.getBody().getNumAddresses()+"\t"+x.getCallingFunctions(monitor).size()+"\t"+cs);
    DecompileResults r=d.decompileFunction(x,30,monitor);
    if(r.getDecompiledFunction()!=null) c.println("// @"+a+"\n"+r.getDecompiledFunction().getC());}
  l.close();c.close();f.close();
  println("aux functions dumped "+n);
 }}
