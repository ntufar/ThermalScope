import SwiftUI

struct DashboardView: View {
    @StateObject private var xpcClient = XPCClient()
    
    var body: some View {
        VStack {
            Text("ThermalScope Dashboard")
                .font(.largeTitle)
                .padding()
            
            if xpcClient.isConnected {
                Text("Status: Connected")
                    .foregroundColor(.green)
            } else {
                Text("Status: Disconnected")
                    .foregroundColor(.red)
            }
            
            List(xpcClient.metrics, id: \.label) { metric in
                HStack {
                    Text(metric.label)
                    Spacer()
                    Text("\(metric.value, specifier: "%.1f") \(metric.unit)")
                }
            }
        }
        .onAppear {
            xpcClient.connect()
        }
    }
}

struct Metric: Identifiable {
    let id = UUID()
    let label: String
    let value: Double
    let unit: String
}
