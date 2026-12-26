import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.mem.*;
import java.io.*;
public class Px3Pre extends GhidraScript{
 public void run() throws Exception{
  AddressSpace s=currentProgram.getAddressFactory().getDefaultAddressSpace();
  Memory m=currentProgram.getMemory();
  for(MemoryBlock b:m.getBlocks()) println("BLK "+b.getName()+" "+b.getStart()+" "+b.getEnd()+" "+b.getSize());
  byte[] a=java.nio.file.Files.readAllBytes(new File("/home/claude/px3/aux.bin").toPath());
  MemoryBlock x=m.createInitializedBlock("auxflash",s.getAddress(0x7fc000L*2),new ByteArrayInputStream(a),a.length,monitor,false);
  x.setExecute(true);
  for(MemoryBlock b:m.getBlocks()) {b.setExecute(true);println("BLK "+b.getName()+" "+b.getStart()+" "+b.getEnd());}
  java.util.TreeSet<Long> e=new java.util.TreeSet<>();
  e.add(0x210L);
  for(int i=2;i<256;i++){long v=m.getInt(s.getAddress(i*4L))&0xffffffL; if(v!=0xffffff&&v<0x55800) e.add(v);}
  long v=m.getInt(s.getAddress(0x7fc000L*2))&0xffffffL; println("aux first "+Long.toHexString(v));
  for(long p:e){Address q=s.getAddress(p*2);disassemble(q);createFunction(q,"vec_"+Long.toHexString(p));println("entry "+q);}
 }}
