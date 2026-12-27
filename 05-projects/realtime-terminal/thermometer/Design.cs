using System;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Windows.Forms;
using System.Runtime.InteropServices;

partial class MonitorForm {
    static Color C(int hex){return Color.FromArgb(255,(hex>>16)&255,(hex>>8)&255,hex&255);}
    static readonly Color ink=C(0x18313d),sub=C(0x506977),paper=C(0xf3f6f7),dark=C(0x153440),
        mint=C(0x68ebca),warm=C(0xffb17a),cool=C(0x86d8ff),blue=C(0x107698),rust=C(0xc65326);
    float zoom;
    bool humidity;
    readonly Button switchPlot=new Button();
    [DllImport("user32.dll")] static extern bool DestroyIcon(IntPtr h);
    static void Wave(Graphics g,float x,float y,Color color){
        using(var pen=new Pen(color,3){LineJoin=LineJoin.Round,StartCap=LineCap.Round,EndCap=LineCap.Round}){
            g.DrawLines(pen,new[]{new PointF(x,y),new PointF(x+6,y),new PointF(x+11,y-10),new PointF(x+17,y+10),new PointF(x+23,y-4),new PointF(x+27,y),new PointF(x+32,y)});
        }
    }
    static Icon Logo(){
        using(var b=new Bitmap(40,40))using(var g=Graphics.FromImage(b)){
            g.SmoothingMode=SmoothingMode.AntiAlias;
            using(var br=new SolidBrush(dark))g.FillEllipse(br,0,0,40,40);
            Wave(g,4,20,mint);IntPtr h=b.GetHicon();
            try{return (Icon)Icon.FromHandle(h).Clone();}finally{DestroyIcon(h);}
        }
    }
    int Px(int v){return (int)Math.Round(v*zoom);}
    void Btn(Button b,string text,int x,int y,int width,bool primary){
        b.Text=text;b.SetBounds(Px(x),Px(y),Px(width),Px(36));b.FlatStyle=FlatStyle.Flat;
        b.FlatAppearance.BorderSize=0;b.Font=new Font("Microsoft YaHei UI",14*zoom,FontStyle.Bold,GraphicsUnit.Pixel);
        b.BackColor=primary?dark:C(0xe4edef);b.ForeColor=primary?Color.White:ink;
        b.Cursor=Cursors.Hand;Controls.Add(b);
    }
    void InitDesign(){
        Text="温湿度测试器";FormBorderStyle=FormBorderStyle.FixedSingle;MaximizeBox=false;
        AutoScaleMode=AutoScaleMode.None;StartPosition=FormStartPosition.CenterScreen;
        var area=Screen.FromPoint(Cursor.Position).WorkingArea;
        using(var g=Graphics.FromHwnd(IntPtr.Zero))
            zoom=Math.Min(Math.Min((area.Height-80)/610f,(area.Width-40)/760f),Math.Min(1.35f,g.DpiX/96));
        ClientSize=new Size(Px(760),Px(610));DoubleBuffered=true;BackColor=paper;Icon=Logo();
        Btn(reset,"重新统计",492,552,106,false);Btn(folder,"打开记录",610,552,122,true);
        Btn(switchPlot,"查看湿度",606,341,102,false);
        switchPlot.Click+=delegate{
            humidity=!humidity;switchPlot.Text=humidity?"查看温度":"查看湿度";Invalidate();
        };
    }
    static void Txt(Graphics g,string s,float x,float y,float n,Color c,bool bold=false,bool num=false,bool right=false){
        using(var f=new Font(num?"Segoe UI":"Microsoft YaHei UI",n,bold?FontStyle.Bold:FontStyle.Regular,GraphicsUnit.Pixel))
        using(var b=new SolidBrush(c))using(var sf=(StringFormat)StringFormat.GenericTypographic.Clone()){
            sf.FormatFlags|=StringFormatFlags.NoWrap;
            if(right)sf.Alignment=StringAlignment.Far;
            g.DrawString(s,f,b,new PointF(x,y),sf);
        }
    }
    static void Line(Graphics g,Color c,int x,int y,int x2,int y2){
        using(var p=new Pen(c))g.DrawLine(p,x,y,x2,y2);
    }
    static void Dot(Graphics g,Color c,float x,float y,float r){
        using(var b=new SolidBrush(c))g.FillEllipse(b,x-r,y-r,2*r,2*r);
    }
    static void Panel(Graphics g,Color c,int x,int y,int w,int h,int d){
        using(var p=new GraphicsPath())using(var b=new SolidBrush(c)){
            p.AddArc(x,y,d,d,180,90);p.AddArc(x+w-d,y,d,d,270,90);
            p.AddArc(x+w-d,y+h-d,d,d,0,90);p.AddArc(x,y+h-d,d,d,90,90);
            p.CloseFigure();g.FillPath(b,p);
        }
    }
    static void Symbol(Graphics g,int x,int y,Color c,bool water){
        using(var p=new Pen(c,2)){
            if(water){
                using(var q=new GraphicsPath()){
                    q.AddBezier(x,y-10,x+3,y-4,x+8,y,x+7,y+4);
                    q.AddBezier(x+7,y+4,x+5,y+12,x-5,y+12,x-7,y+4);
                    q.AddBezier(x-7,y+4,x-8,y,x-3,y-4,x,y-10);g.DrawPath(p,q);
                }
            }else{
                g.DrawArc(p,x-3,y-10,6,6,180,180);
                g.DrawLine(p,x-3,y-7,x-3,y+1);g.DrawLine(p,x+3,y-7,x+3,y+1);
                g.DrawArc(p,x-5,y,10,10,-54,288);Dot(g,c,x,y+5,2);
            }
        }
    }
    protected override void OnPaint(PaintEventArgs e){
        base.OnPaint(e);var g=e.Graphics;
        g.ScaleTransform(zoom,zoom);g.SmoothingMode=SmoothingMode.AntiAlias;
        g.TextRenderingHint=System.Drawing.Text.TextRenderingHint.ClearTypeGridFit;
        var mist=C(0xb2cbd3);
        using(var b=new SolidBrush(dark))g.FillRectangle(b,0,0,760,217);
        Wave(g,30,32,mint);Txt(g,"温湿度测试器",76,17,21,Color.White,true);
        string right=active?link+"  /  "+selected+"     "+(valid?"实时采集  2 Hz":msg):msg;
        Txt(g,right,706,22,15,valid?mint:mist,true,false,true);
        Dot(g,valid?mint:warm,722,33,4);
        Line(g,C(0x32505d),30,63,730,63);Line(g,C(0x32505d),380,86,380,188);
        for(int i=0;i<2;i++){
            int x=i==0?46:424;Color c=i==0?warm:cool;
            Symbol(g,x+7,99,c,i==1);
            Txt(g,i==0?"空气温度":"相对湿度",x+26,88,16,c,true);
            string reading=valid?(i==0?temp:rh).ToString("F2"):"—";
            float size=reading.Length>5?59:70;
            Txt(g,reading,x-3,106+(70-size),size,Color.White,true,true);
            Txt(g,i==0?"°C":"% RH",x+215,139,24,c,true,true);
        }
        Panel(g,Color.White,28,235,704,80,24);
        string[] labels={"最高温度","最低温度","平均温度"};
        double[] stats={hi,lo,sampleCount==0?0:sum/sampleCount};
        for(int i=0;i<3;i++){
            int x=55+i*234;
            if(i>0)Line(g,C(0xe2e9ec),x-27,251,x-27,299);
            Txt(g,labels[i],x,247,14,sub);
            Txt(g,sampleCount==0?"—":stats[i].ToString("F2")+" °C",x,267,26,ink,true,true);
            Txt(g,new[]{"↑","↓","≈"}[i],x+163,254,25,new[]{rust,blue,sub}[i],true,true);
        }
        Panel(g,Color.White,28,329,704,206,24);
        string unit=humidity?"%":"°C";
        Txt(g,humidity?"湿度趋势":"温度趋势",53,346,18,ink,true);
        Txt(g,"最近 120 个读数",151,350,14,sub);
        double[] data=(humidity?humid:history).ToArray();
        if(data.Length>0){
            double low=data[0],high=data[0];
            foreach(double n in data){low=Math.Min(low,n);high=Math.Max(high,n);}
            double mid=(high+low)/2,range=Math.Max((high-low)*1.35,humidity?1.0:0.4);
            for(int j=0;j<3;j++){
                int y=397+47*j;Line(g,C(0xe1ebef),128,y,706,y);
                Txt(g,(mid+range*(1-j)/2).ToString("F2")+unit,117,y-10,14,sub,false,true,true);
            }
            Color color=humidity?blue:rust;
            var pts=new PointF[data.Length];
            for(int i=0;i<data.Length;i++)pts[i]=new PointF(704-(data.Length-1-i)*574f/119,444-(float)((data[i]-mid)/range)*94);
            if(pts.Length>1){
                using(var path=new GraphicsPath())using(var brush=new LinearGradientBrush(new Rectangle(0,394,1,99),Color.FromArgb(65,color),Color.FromArgb(0,color),90f))
                using(var pen=new Pen(color,2.1f){LineJoin=LineJoin.Round}){
                    path.AddLines(pts);path.AddLine(704,491,pts[0].X,491);path.CloseFigure();g.FillPath(brush,path);g.DrawLines(pen,pts);
                }
            }
            var end=pts[pts.Length-1];Dot(g,Color.FromArgb(48,color),end.X,end.Y,8);Dot(g,color,end.X,end.Y,4);
            Txt(g,"较早",128,502,13,sub);Txt(g,"最新",706,502,13,sub,false,false,true);
        }else Txt(g,"等待有效读数",327,427,16,sub);
        Txt(g,logError?"文件写入失败":"本次已记录 "+sampleCount.ToString("N0")+" 组",31,560,15,logError?rust:ink,true);
        Txt(g,"SHT3x   /   STM32F401",265,560,15,sub,false,true);
    }
}
