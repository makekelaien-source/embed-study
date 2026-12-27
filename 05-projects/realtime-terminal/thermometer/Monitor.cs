using System;
using System.IO;
using System.IO.Ports;
using System.Text;
using System.Diagnostics;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Windows.Forms;
using Microsoft.Win32;
using System.Collections.Generic;
using System.Globalization;
using System.Runtime.InteropServices;

partial class MonitorForm : Form {
    const string usb=@"SYSTEM\CurrentControlSet\Enum\USB\";
    const string dap="07000001004200164300000d56314e36a5a5a5a597969908";
    static readonly string root=Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),"TerminalThermo");
    static readonly string logs=Path.Combine(root,"logs");
    SerialPort port;
    readonly List<byte> rx=new List<byte>();
    readonly Queue<double> history=new Queue<double>();
    readonly Timer timer=new Timer();
    readonly Queue<double> humid=new Queue<double>();
    readonly Button reset=new Button(),folder=new Button();
    readonly NotifyIcon tray=new NotifyIcon();
    readonly Stopwatch clock=Stopwatch.StartNew();
    long last=-1, nextCheck, tick, sampleCount;
    int seq=-1;
    double temp,rh,lo,hi,sum;
    string selected="", file="",link="",msg="等待连接";
    bool exiting, active, valid, logError;
    [DllImport("user32.dll")] static extern bool SetProcessDPIAware();
    [DllImport("user32.dll")] static extern bool SetForegroundWindow(IntPtr handle);
    MonitorForm(){
        InitDesign();
        reset.Click+=delegate{NewSession();Invalidate();};
        folder.Click+=delegate{Process.Start("explorer.exe",logs);};
        tray.Icon=Icon;tray.Text="温湿度测试器";tray.Visible=true;
        var menu=new ContextMenuStrip();
        menu.Items.Add("显示温湿度",null,delegate{Reveal();});
        menu.Items.Add("退出监测",null,delegate{exiting=true;Application.Exit();});
        tray.ContextMenuStrip=menu;tray.MouseClick+=delegate(object sender,MouseEventArgs e){if(e.Button==MouseButtons.Left)Reveal();};
        FormClosing+=delegate(object sender,FormClosingEventArgs e){
            if(!exiting && e.CloseReason==CloseReason.UserClosing){e.Cancel=true;Hide();}
        };
        timer.Interval=50;timer.Tick+=delegate{Poll();};timer.Start();
        Application.ApplicationExit+=delegate{timer.Stop();ClosePort();tray.Visible=false;tray.Dispose();};
    }
    [StructLayout(LayoutKind.Sequential)]
    struct Key {public Guid fmt;public uint pid;}
    [DllImport("cfgmgr32.dll",CharSet=CharSet.Unicode)]
    static extern int CM_Locate_DevNodeW(out uint node,string id,uint flags);
    [DllImport("cfgmgr32.dll",CharSet=CharSet.Unicode)]
    static extern int CM_Get_DevNode_PropertyW(uint node,ref Key k,out uint type,out long value,ref uint len,uint flags);
    static long Arrival(string id){
        uint node,type,len=8;long value;
        if(CM_Locate_DevNodeW(out node,id,0)!=0)return -1;
        Key k=new Key{fmt=new Guid("83da6326-97a6-4088-9453-a1923f573b29"),pid=102};
        return CM_Get_DevNode_PropertyW(node,ref k,out type,out value,ref len,0)==0?value:0;
    }
    static long arrival;
    static string FindDevice(string parent,string serial,string iface){
        using(var p=Registry.LocalMachine.OpenSubKey(usb+parent+"\\"+serial))
        using(var i=Registry.LocalMachine.OpenSubKey(usb+parent+iface)){
            if(p==null || i==null)return "";
            string id=p.GetValue("ContainerID") as string;
            if(String.IsNullOrEmpty(id))return "";
            foreach(string key in i.GetSubKeyNames()){
                using(var k=i.OpenSubKey(key))
                using(var param=i.OpenSubKey(key+@"\Device Parameters")){
                    if(k==null||param==null||!id.Equals(k.GetValue("ContainerID") as string,StringComparison.OrdinalIgnoreCase))continue;
                    string name=param.GetValue("PortName") as string;
                    if(String.IsNullOrEmpty(name)||Array.IndexOf(SerialPort.GetPortNames(),name)<0)continue;
                    long stamp=Arrival(@"USB\"+parent+iface+@"\"+key);
                    if(stamp<0)continue;
                    arrival=Math.Max(stamp,Arrival(@"USB\"+parent+@"\"+serial));
                    return name;
                }
            }
        }
        return "";
    }
    static string Detect(out string label){
        label="USB-C";
        string name=FindDevice("VID_CAFE&PID_4001","ZBXTH401D41","&MI_00");
        if(name!="")return name;
        name=FindDevice("VID_CAFE&PID_4001","ZBXTH401D41","");
        if(name!="")return name;
        label="DAP";
        return FindDevice("VID_0D28&PID_0204",dap,"&MI_01");
    }
    void NewSession(){
        lastFrame=-1;sampleCount=0;lo=hi=sum=0;history.Clear();humid.Clear();valid=false;seq=-1;logError=false;
        file=Path.Combine(logs,DateTime.Now.ToString("yyyyMMdd-HHmmss-fff")+".csv");
    }
    void ClosePort(){
        if(port!=null){try{port.Dispose();}catch(IOException){}port=null;}
        rx.Clear();valid=false;last=-1;
    }

    long generation, nextOpen, opened, raised, lastFrame=-1;
    bool waiting;
    static System.Threading.EventWaitHandle show,stopApp,releasePort;
    void Note(string text){
        try{File.AppendAllText(Path.Combine(root,"events.log"),DateTime.Now.ToString("o")+" "+text+Environment.NewLine);}catch(IOException){}
    }
    void Reveal(){
        if(!Visible){CenterToScreen();Show();}
        WindowState=FormWindowState.Normal;
        TopMost=true;BringToFront();Activate();SetForegroundWindow(Handle);
        raised=clock.ElapsedMilliseconds+1400;
        Note("show "+link+" "+selected+" arrival="+generation);
    }
    protected override void WndProc(ref Message m){
        if(m.Msg==0x219)nextCheck=0;
        base.WndProc(ref m);
    }
    public static bool NewConnection(string previous,string next,string oldLink,string newLink,long prior,long current){
        return next!=previous || (next!="" && (oldLink!=newLink || prior!=current));
    }
    public static bool Restarted(int previous,int current){
        return previous>=0 && current<previous && !(previous>65000 && current<512);
    }
    void Poll(){
        if(stopApp.WaitOne(0)){exiting=true;Application.Exit();return;}
        if(show.WaitOne(0))Reveal();
        if(releasePort.WaitOne(0)){
            ClosePort();nextOpen=clock.ElapsedMilliseconds+6000;
            msg="已释放串口";Note("released port for device maintenance");
        }
        long now=clock.ElapsedMilliseconds;
        if(TopMost && now>=raised)TopMost=false;
        try{
            if(now>=nextCheck){
                nextCheck=now+250;
                string label;
                string name=Detect(out label);
                if(NewConnection(selected,name,link,label,generation,arrival)){
                    ClosePort();selected=name;link=label;active=name!="";generation=arrival;
                    nextOpen=0;waiting=false;
                    if(active){NewSession();msg="等待数据";Reveal();}
                    else {msg="已断开";Note("disconnect");Invalidate();}
                }
            }
            if(active && port==null && now>=nextOpen){
                port=new SerialPort(selected,9600);port.DtrEnable=true;port.ReadTimeout=80;
                port.Open();port.DiscardInBuffer();opened=now;last=now;msg="等待数据";
            }
            if(port!=null){
                int n=Math.Min(2048,port.BytesToRead);
                if(n>0){
                    byte[] b=new byte[n];int got=port.Read(b,0,n);
                    for(int i=0;i<got;i++)rx.Add(b[i]);
                    Parse();
                }
                if(now-last>1800){
                    msg="等待设备恢复";valid=false;waiting=true;
                    if(now-opened>3800){ClosePort();nextOpen=now+200;}
                }
            }
        }catch(Exception ex){
            ClosePort();msg="正在重连";waiting=true;nextOpen=now+700;
            if(tick%20==0)Note(ex.Message);
        }
        if(++tick%10==0){
            Invalidate();
            try{File.WriteAllText(Path.Combine(root,"status.txt"),DateTime.Now.ToString("o")+" "+link+" "+selected+" "+msg+" count="+sampleCount+" visible="+Visible+" window="+WindowState+" last="+seq+" arrival="+generation+" file="+file);}catch(IOException){}
        }
    }
    static byte Crc(List<byte> b,int start,int len){
        byte v=255;
        for(int i=start;i<start+len;i++){
            v^=b[i];
            for(int j=0;j<8;j++)v=(byte)((v<<1)^((v&128)==0?0:49));
        }
        return v;
    }
    void Parse(){
        while(rx.Count>=12){
            if(rx[0]!=84||rx[1]!=72||Crc(rx,0,11)!=rx[11]){rx.RemoveAt(0);continue;}
            int id=rx[3]+256*rx[4];
            bool ok=rx[2]==1&&Crc(rx,5,2)==rx[7]&&Crc(rx,8,2)==rx[10];
            double t=-45+175.0*(rx[5]*256+rx[6])/65535;
            double h=100.0*(rx[8]*256+rx[9])/65535;
            rx.RemoveRange(0,12);
            bool restart=Restarted(seq,id);
            bool gap=lastFrame>=0 && clock.ElapsedMilliseconds-lastFrame>1800;
            if(waiting || restart || gap){
                Note("resumed prior="+seq+" new="+id+" gap="+gap+" restart="+restart);
                waiting=false;NewSession();Reveal();
            }
            if(id==seq)continue;
            seq=id;lastFrame=last=clock.ElapsedMilliseconds;
            if(!ok){valid=false;msg="传感器无有效读数";continue;}
            temp=t;rh=h;valid=true;msg="采集中  2 Hz";
            if(sampleCount==0)lo=hi=t;
            lo=Math.Min(lo,t);hi=Math.Max(hi,t);sum+=t;sampleCount++;
            humid.Enqueue(h);if(humid.Count>120)humid.Dequeue();
            history.Enqueue(t);if(history.Count>120)history.Dequeue();
            try{
                using(var w=new StreamWriter(file,true,new UTF8Encoding(true))){
                    if(w.BaseStream.Length==0)w.WriteLine("time,sequence,temperature_C,humidity_RH,min_C,max_C,average_C,count");
                    w.WriteLine(String.Format(CultureInfo.InvariantCulture,"{0:o},{1},{2:F5},{3:F5},{4:F5},{5:F5},{6:F5},{7}",DateTimeOffset.Now,id,t,h,lo,hi,sum/sampleCount,sampleCount));
                }
                logError=false;
            }catch(Exception){logError=true;}
            Invalidate();
        }
    }

    [STAThread] static void Main(string[] args){
        bool first;
        using(var mutex=new System.Threading.Mutex(true,@"Local\TerminalThermoZBX",out first))
        using(show=new System.Threading.EventWaitHandle(false,System.Threading.EventResetMode.AutoReset,@"Local\ZBXTempShow"))
        using(stopApp=new System.Threading.EventWaitHandle(false,System.Threading.EventResetMode.AutoReset,@"Local\ZBXTempStop"))
        using(releasePort=new System.Threading.EventWaitHandle(false,System.Threading.EventResetMode.AutoReset,@"Local\ZBXTempRelease")){
            if(!first){if(args.Length==0)show.Set();return;}
            SetProcessDPIAware();
            Directory.CreateDirectory(logs);
            Application.EnableVisualStyles();
            var f=new MonitorForm();
            if(args.Length==0)f.Reveal();
            Application.Run();GC.KeepAlive(f);
        }
    }
}
